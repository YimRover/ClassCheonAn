
import sys
from random import randint
import pygame
from pygame.locals import Rect, QUIT, KEYDOWN, K_LEFT, K_RIGHT, K_SPACE

pygame.init()
pygame.key.set_repeat(5, 5)
SURFACE = pygame.display.set_mode((600, 600))
FPSCLOCK = pygame.time.Clock()

class Drawable:
    """ 전체의 그리기 객체의 슈퍼 클래스 """
    def __init__(self, rect, offset0, offset1):
        strip = pygame.image.load("strip.png")
        # 그리는 이미지의 배열
        self.images = (pygame.Surface((24, 24), pygame.SRCALPHA), pygame.Surface((24, 24), pygame.SRCALPHA))
        # pygame.SRCALPHA 투명도
        self.rect = rect # 그리는 이미지의 위치와 크기
        self.count = 0 # 그리는 이미지를 전환하기 위한 카운터
        self.images[0].blit(strip, (0, 0), Rect(offset0, 0, 24, 24))
        self.images[1].blit(strip, (0, 0), Rect(offset1, 0, 24, 24))

    def move(self, diff_x, diff_y):
        """ 객체를 이동 """
        self.count += 1
        self.rect.move_ip(diff_x, diff_y)

    def draw(self):
        """ 객체를 그리기 """
        # count 값이 짝수일때 images[0] 선택
        # count 값이 홀수일때 images[1] 선택
        image = self.images[0] if self.count % 2 == 0 else self.images[1]
        SURFACE.blit(image, self.rect.topleft)

class Ship(Drawable):
    """ 내 캐릭터 객체 """
    # 내 캐릭터의 초기 위치는 (300, 350) 크기는 (24, 24), 내 캐릭터은 두장의 이미지를 전환할 필요가 없기 때문에  같은 옵셋값을 192로 지정
    def __init__(self):
        super().__init__(Rect(300, 550, 24, 24), 192, 192)

class Beam(Drawable):
    """ 빔 객체 """
    def __init__(self):
        super().__init__(Rect(300, 0, 24, 24), 0, 24)

class Bomb(Drawable):
    """ 폭탄 객체 """
    # 옵셋 위치를 48과 72로 폭탄이미지가 바뀌도록 함. 또 폭탄을 던지는 타이밍을 조정하는 속성 프로퍼티 time 을 추가하고 5부터 220까지 난수로 초기화
    def __init__(self):
        super().__init__(Rect(300, -50, 24, 24), 48, 72)
        self.time = randint(5, 220)

class Alien(Drawable):
    """ 외계인 객체 """
    def __init__(self, rect, offset, score):
        super().__init__(rect, offset, offset+24)
        self.score = score

def main():
    """ 메인 루틴 """
    sys_font = pygame.font.SysFont(None, 72)
    score_font = pygame.font.SysFont(None, 36)
    message_clear = sys_font.render("!!CLEARED!!", True, (0, 255, 225))
    message_over = sys_font.render("GAME OVER!!", True, (0, 255, 225))
    message_rect = message_clear.get_rect()
    message_rect.center = (300, 300)
    game_over = False
    moving_left = True
    moving_down = False
    move_interval = 20
    counter = 0  # 시간 관리용의 카운터
    score = 0
    aliens = []  # 외계인 객체를 저장하는 리스트
    bombs = []  # 폭탄 객체를 저장하는 리스트
    ship = Ship()  # 내 캐릭터 객체
    beam = Beam()

    # 외계인 나열과 초기화
    for ypos in range(4):
        offset = 96 if ypos < 2 else 144
        for xpos in range(10):
            rect = Rect(100 + xpos * 50, ypos * 50 + 50, 24, 24)
            alien = Alien(rect, offset, (4 - ypos) * 10)
            aliens.append(alien)

    # 폭탄을 설정
    for _ in range(4):
        bombs.append(Bomb())

    while True:
        ship_move_x = 0
        for event in pygame.event.get():
            if event.type == QUIT:
                pygame.quit()
                sys.exit()
            elif event.type == KEYDOWN:
                if event.key == K_LEFT:
                    ship_move_x = -5
                elif event.key == K_RIGHT:
                    ship_move_x = +5
                elif event.key == K_SPACE and beam.rect.bottom < 0:
                    beam.rect.center = ship.rect.center
                    '''
                    스페이스바를 누르면, **총알(beam)**을 발사
                    '''
        if not game_over:
            counter += 1
            # 내 캐릭터를 이동
            ship.move(ship_move_x, 0)

            # 빔을 이동
            beam.move(0, -15)

            # 외계인을 이동
            area = aliens[0].rect.copy()
            for alien in aliens:
                area.union_ip(alien.rect)

            if counter % move_interval == 0:
                move_x = -5 if moving_left else 5
                move_y = 0



# 외계인 위치 없데이트
                for alien in aliens:
                    alien.move(move_x, move_y)

            if area.bottom > 550:
                game_over = True

            # 폭탄을 이동
            for bomb in bombs:
                if bomb.time < counter and bomb.rect.top < 0:
                    enemy = aliens[randint(0, len(aliens) - 1)]
                    bomb.rect.center = enemy.rect.center

                if bomb.rect.top > 0:
                    bomb.move(0, 10)

                if bomb.rect.top > 600:
                    bomb.time += randint(50, 250)
                    bomb.rect.top = -50

                if bomb.rect.colliderect(ship.rect):
                    game_over = True

            # 빔과 외계인 충돌?
            tmp = []
            for alien in aliens:
                if alien.rect.collidepoint(beam.rect.center):
                    beam.rect.top = -50
                    score += alien.score
                else:
                    tmp.append(alien)

            aliens = tmp
            if len(aliens) == 0:
                game_over = True


        # 그리기
        SURFACE.fill((0, 0, 0))
        for alien in aliens:
            alien.draw()
        ship.draw()
        beam.draw()
        for bomb in bombs:
            bomb.draw()

        score_str = str(score).zfill(5)
        score_image = score_font.render(score_str, True, (0, 255, 0))
        SURFACE.blit(score_image, (500, 10))

        if game_over:
            if len(aliens) == 0:
                SURFACE.blit(message_clear, message_rect.topleft)
            else:
                SURFACE.blit(message_over, message_rect.topleft)

        pygame.display.update()
        FPSCLOCK.tick(50)

if __name__ == '__main__':
    main()
