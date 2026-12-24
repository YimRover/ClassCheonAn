# 2인용 크로스 플랫폼 TCP 중계 서버

교수님이 제공한 Linux C++ TCP 중계 서버를 기반으로 Windows(MSYS2 UCRT64)와 Ubuntu에서 동일한 소스 코드를 사용하도록 수정한 학습용 서버입니다.

## 파일 구성

- `server.cpp`: 연결 관리, 송수신, 패킷 중계, 스레드 관리
- `socket_platform.hpp`: Windows/Linux의 소켓 자료형과 API 차이 처리
- `test_server.py`: Python 표준 라이브러리를 이용한 자동 통신 테스트

기존 프로젝트의 server 폴더에 위 파일들을 옮겨 주세요. 기존 `original_server.cpp`는 수정하지 말고 보관합니다. 이미 server.cpp와 socket_platform.hpp가 있다면 별도로 백업한 뒤 교체하세요.

## Windows (VS Code PowerShell + MSYS2 UCRT64)

C++20을 지원하는 G++가 PATH에 등록되어 있어야 합니다.

```powershell
g++ --version
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread server.cpp -o server.exe -lws2_32
.\server.exe 9190
```

`-lws2_32`는 Windows의 Winsock 라이브러리를 링크합니다.
다른 터미널에서 자동 테스트를 실행합니다. 테스트는 자체적으로 별도 포트에 서버를 실행하므로 기존 서버와 동시에 실행해도 됩니다.

```powershell
python test_server.py .\server.exe
```

## Ubuntu

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread server.cpp -o server
./server 9190
```

다른 터미널에서:

```bash
python3 test_server.py ./server
```

## 사용 방법

동일한 컴퓨터의 Python/Pygame 클라이언트에서 `127.0.0.1:9190`에 접속합니다.
다른 PC에서는 서버 PC의 같은 네트워크 내 IPv4 주소와 포트 9190을 입력합니다.
서버는 교수님 코드처럼 모든 IPv4 인터페이스에서 접속을 받습니다. 방화벽 허용이 필요하면 신뢰할 수 있는 개인/실습 네트워크에만 허용하세요. 공용 인터넷에 개방하거나 공유기 포트 포워딩할 필요는 없습니다.
서버를 종료하려면 실행 터미널에서 Ctrl+C를 누릅니다.
서버에는 최대 두 명이 접속할 수 있고, 한 명이 끊기면 새 연결을 받을 수 있습니다.

## 통신 프로토콜 (기존 교수님 코드와 동일)

TCP 스트림의 메시지 단위는 다음과 같습니다.

| 필드 | 크기 | 내용 |
|---|---|---|
| 길이 헤더 | 4바이트 | 본문 바이트 수, unsigned 32-bit big-endian |
| 본문 | 헤더에 명시된 길이 | 문자열, JSON 또는 바이너리 그대로 |

최대 본문 크기는 1 MiB (1,048,576바이트)이며 빈 메시지도 허용합니다. 서버는 송신자 자신에게 메시지를 되돌려 보내지 않고 현재 연결된 상대방에게 전달합니다. 상대방이 없을 때 보낸 메시지는 저장하지 않습니다. 서버 접속 성공이나 상대 입장을 알리는 별도 패킷은 보내지 않습니다.

Python 송신 예시 (JSON):

```python
import json
import struct

payload = json.dumps({"type": "MOVE", "x": 120, "y": 300}).encode("utf-8")
sock.sendall(struct.pack("!I", len(payload)) + payload)
```

수신 시에는 4바이트 헤더를 정확히 읽고, 해당 길이만큼 본문을 반복 수신해야 합니다. `recv()` 한 번으로 완전한 메시지가 온다고 가정하면 안 됩니다. 자동 테스트의 `recv_exact()`와 `receive()`를 참고하세요.

## 플랫폼 차이

| 항목 | Windows | Ubuntu |
|---|---|---|
| 소켓 타입 | SOCKET | int |
| 유효하지 않은 소켓 | INVALID_SOCKET | -1 |
| 초기화 | WSAStartup | SIGPIPE 무시 |
| 자원 종료 | closesocket | close |
| 송수신 중지 | SD_BOTH | SHUT_RDWR |
| 송신 타임아웃 | DWORD 밀리초 | timeval |
| 바인딩 옵션 | SO_EXCLUSIVEADDRUSE | SO_REUSEADDR |
| 라이브러리 정리 | WSACleanup | 별도 작업 없음 |

추가로 TCP_NODELAY를 사용하여 작은 게임 상태 패킷의 지연을 줄이도록 설정했습니다. 송신 타임아웃은 기존처럼 1초이며 각 blocking send 호출에 적용되는 제한이지 전체 메시지 송신의 엄격한 1초 마감은 아닙니다. Windows에서 단독 바인딩 옵션 사용으로 종료 직후 재시작이 일시적으로 제한될 수 있습니다.

## 검증 결과

제공된 파일은 Linux(Debian, GCC 14.2, C++20) 환경에서 `-Wall -Wextra -Wpedantic`으로 경고 없이 컴파일했습니다. Python 자동 테스트에서 다음 항목들이 통과했습니다.

- 잘못된 포트 거절
- 2인 접속과 세 번째 접속 거절
- 분할된 TCP 프레임 수신 및 송신자에게 되돌려 보내지 않음
- 양방향 전달, 바이너리 및 빈 메시지, 연속 프레임
- 최대 1 MiB 메시지 전달 및 초과 메시지 거절
- 재접속
- 두 클라이언트 접속 중 SIGINT(Ctrl+C) 정상 종료

Windows 컴파일러와 실행 환경은 여기서 사용할 수 없으므로 Windows에서 실제 빌드/실행은 아직 검증하지 않았습니다. Windows 자동 테스트는 통신 검증을 실행하며 Ctrl+C 종료는 수동으로 확인해야 합니다.

## 현재 범위와 다음 단계

이 서버는 대전 게임의 데이터 중계 서버입니다. 매칭, 플레이어 번호 배정, 게임 규칙, 체력·충돌 판정, 인증, 암호화, 치트 방지 기능은 구현하지 않았습니다. Pygame 클라이언트에서 위치/발사/상태 데이터를 정의하고 서버와 동일한 패킷 규격으로 송수신하는 단계가 다음입니다.
