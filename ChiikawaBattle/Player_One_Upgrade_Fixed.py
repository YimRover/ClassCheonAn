import pygame
import sys
import threading
import socket
import queue
import struct

# ---------------------------------------------------------------------------
# 통신 규약
#   [4바이트 길이(big-endian)] [본문]
#   보내는 본문 : y좌표(int), 체력(unsigned char), 발사 여부(bool) = 6바이트
#   받는 본문   : 서버가 앞에 "[Client 4] : " 를 붙이므로 맨 뒤 6바이트만 사용
# ---------------------------------------------------------------------------
HEADER_FMT = "!I"
HEADER_SIZE = struct.calcsize(HEADER_FMT)  # 4
STATE_FMT = "!iB?"
STATE_SIZE = struct.calcsize(STATE_FMT)  # 6

MAX_HP = 5
FIRE_COOLDOWN = 250  # 총알 발사 간격 (ms)
TIMEOUT = 3000  # 이 시간(ms) 동안 소식이 없으면 상대가 나간 것으로 본다

received_queue = queue.Queue()  # Player Two 에서 오는 정보를 담는 자료형
disconnected = threading.Event()  # 서버와 연결이 끊기면 set


def recv_all(sock: socket.socket, length: int) -> bytes | None:
    """정확히 length 바이트를 받는다. 연결이 끊기면 None."""
    buffer = b""
    while len(buffer) < length:
        chunk = sock.recv(length - len(buffer))
        if not chunk:  # b"" : 연결 종료
            return None
        buffer += chunk
    return buffer


def recv_message(sock: socket.socket) -> bytes | None:
    header = recv_all(sock, HEADER_SIZE)
    if header is None:
        return None
    (length,) = struct.unpack(HEADER_FMT, header)
    return recv_all(sock, length)


def send_message(sock: socket.socket, body: bytes) -> None:
    sock.sendall(struct.pack(HEADER_FMT, len(body)) + body)


def receive_task(sock: socket.socket):
    try:
        while (message := recv_message(sock)) is not None:
            if len(message) >= STATE_SIZE:
                received_queue.put(struct.unpack(STATE_FMT, message[-STATE_SIZE:]))
    except OSError:
        pass  # 소켓이 닫힘
    disconnected.set()


def main():
    # 네트워크 설정
    IP = "127.0.0.1"  # 서버 IP 주소를 넣어 주면 됨.
    PORT = 9190
    try:
        sock = socket.create_connection((IP, PORT), timeout=5)  # TCP
    except OSError as e:
        sys.exit(f"서버({IP}:{PORT})에 접속할 수 없습니다: {e}")
    sock.settimeout(None)
    sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)  # 작은 메시지도 바로 전송
    print("Player One connected ....")
    threading.Thread(target=receive_task, args=(sock,), daemon=True).start()

    # 파이게임 초기화
    pygame.init()
    # 화면 설정
    WHITE = (255, 255, 255)
    BLACK = (0, 0, 0)
    RED = (255, 0, 0)
    BLUE = (0, 0, 255)

    (WIDTH, HEIGHT) = (800, 800)
    screen = pygame.display.set_mode((WIDTH, HEIGHT))
    pygame.display.set_caption("2인용 슈팅 게임 : Player One")
    font = pygame.font.Font(None, 36)
    big_font = pygame.font.Font(None, 80)

    # 플레이어의 속성
    (player_width, player_height) = (20, 60)  # 사각형
    player1 = pygame.Rect(0, HEIGHT // 2, player_width, player_height)  # 나
    player2 = pygame.Rect(WIDTH - player_width, HEIGHT // 2, player_width, player_height)  # 상대편
    player_speed = 7
    player1_hp = MAX_HP
    player2_hp = MAX_HP

    # 총알 속성
    (bullet_width, bullet_height) = (10, 5)
    bullet_speed = 15
    player1_bullets = []
    player2_bullets = []
    last_fire_time = -FIRE_COOLDOWN
    last_received_time = None  # 상대에게서 마지막으로 소식을 받은 시각

    def fire_player1():
        player1_bullets.append(pygame.Rect(
            player1.right, player1.centery - bullet_height // 2,
            bullet_width, bullet_height
        ))

    def fire_player2():
        player2_bullets.append(pygame.Rect(
            player2.left - bullet_width, player2.centery - bullet_height // 2,
            bullet_width, bullet_height
        ))

    # clock 설정
    clock = pygame.time.Clock()

    running = True
    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
        now = pygame.time.get_ticks()

        # Player Two (서버로부터 전송되는 데이터) : 쌓인 것을 모두 처리
        while not received_queue.empty():
            (player2.y, player2_hp, opponent_fired) = received_queue.get()
            last_received_time = now
            if opponent_fired:
                fire_player2()

        # 게임 상태
        online = last_received_time is not None and now - last_received_time < TIMEOUT
        game_over = player1_hp == 0 or player2_hp == 0
        playing = online and not game_over and not disconnected.is_set()

        is_fired = False
        if playing:
            # 키입력 처리
            keys = pygame.key.get_pressed()

            # Player One 이동
            if keys[pygame.K_UP]:
                player1.y -= player_speed
            if keys[pygame.K_DOWN]:
                player1.y += player_speed
            player1.y = max(0, min(player1.y, HEIGHT - player_height))

            # Player One 총알 발사
            if (keys[pygame.K_SPACE] and len(player1_bullets) < 5
                    and now - last_fire_time >= FIRE_COOLDOWN):
                is_fired = True
                last_fire_time = now
                fire_player1()

            # 총알의 이동
            player1_bullets = [b.move(bullet_speed, 0) for b in player1_bullets if b.x < WIDTH]
            player2_bullets = [b.move(-bullet_speed, 0) for b in player2_bullets if b.x > -bullet_width]

            # 피격 판정 : 체력은 맞은 쪽이 직접 계산해서 상대에게 알려 준다.
            # (양쪽에서 따로 깎으면 네트워크 지연 때문에 결과가 달라질 수 있음)
            hits = [b for b in player2_bullets if b.colliderect(player1)]
            player1_hp = max(0, player1_hp - len(hits))
            player2_bullets = [b for b in player2_bullets if not b.colliderect(player1)]
            # 내 총알이 상대에 닿으면 화면에서만 지운다.
            player1_bullets = [b for b in player1_bullets if not b.colliderect(player2)]

        # 내 상태 전송
        if not disconnected.is_set():
            try:
                send_message(sock, struct.pack(STATE_FMT, player1.y, player1_hp, is_fired))
            except OSError:
                disconnected.set()

        # 화면에 보여 줄 안내 문구
        if player1_hp == 0 and player2_hp == 0:
            text = "DRAW"
        elif player1_hp == 0:
            text = "YOU LOSE"
        elif player2_hp == 0:
            text = "YOU WIN"
        elif disconnected.is_set():
            text = "SERVER LOST"
        elif last_received_time is None:
            text = "WAITING..."
        elif not online:
            text = "OPPONENT LEFT"
        else:
            text = ""

        # 객체 그리기
        screen.fill(WHITE)  # 화면을 흰색으로 채운다.
        pygame.draw.rect(screen, BLUE, player1)
        pygame.draw.rect(screen, RED, player2)

        # 총알들 그리기
        for bullet in player1_bullets + player2_bullets:
            pygame.draw.rect(screen, BLACK, bullet)

        # 체력과 안내 문구 그리기
        screen.blit(font.render(f"HP {player1_hp}", True, BLUE), (40, 10))
        hp_image = font.render(f"HP {player2_hp}", True, RED)
        screen.blit(hp_image, (WIDTH - 40 - hp_image.get_width(), 10))
        if text:
            image = big_font.render(text, True, BLACK)
            screen.blit(image, image.get_rect(center=(WIDTH // 2, HEIGHT // 2)))

        # 화면 업데이트
        pygame.display.update()
        clock.tick(60)

    sock.close()
    pygame.quit()


if __name__ == "__main__":
    main()
