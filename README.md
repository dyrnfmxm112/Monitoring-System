# Monitoring-System

## 1. 프로젝트 개요
C언어와 Windows Socket을 활용한 TCP/IP 기반 실시간 가상의 장비 모니터링 시스템입니다.

가상 장비 5대의 온도, 전압, 전류 데이터를 생성하고, 장비의 상태를 판단합니다.

Simulator는 장비 데이터를 생성하고 로그 파일에 기록하며,
Monitor는 Simulator로부터 데이터를 수신하여 출력합니다.

네트워크 프로그래밍을 이해하고, C언어를 활용한 데이터 처리 경험을 쌓기 위해 개발했습니다.

## 2. 개발 환경

- 개발 언어:	C
- 운영체제:	Windows 11
- 개발 도구:	Microsoft Visual Studio
- 통신 방식:	TCP/IP (IPv4)
- 네트워크 API:	WinSock 2.2
- 버전 관리:	Git, GitHub

## 3. 전체 시스템 구성
<img width="473" height="758" alt="image" src="https://github.com/user-attachments/assets/02634d64-13a9-4b46-8f3e-5b724267487f" />


- 통신 주소 : 127.0.0.1 (Localhost)
- 포트 번호 : 12345
- 데이터 갱신 주기 : 약 1초
  
### 3.1 소스코드 구성
코드의 가독성을 높이기 위해 모듈화 했습니다.
- simulator.c : 프로그램 전체 흐름, 데이터 송신
- device.c , device.h : 장비 초기화, 데이터 갱신 , 상태 판단
- server.c , server.h : 소켓 생성, 주소 설정 , 연결 대기
- log.c , log.h : 로그 파일 생성 , 데이터 기록

- monitor.c : 서버 연결 , 실시간 데이터 수신

## 4. 주요 기능

### 4.1 가상 장비 데이터 생성 및 갱신

5대의 가상 장비에 각각 ID를 부여하고, 약 1초마다 난수를 이용해 측정값을 변경합니다.

### 4.2 장비 상태 판단 및 자동 정지
- 설정된 값에 따라 NORMAL, WARNING, DANGER 상태로 구분
- DANGER 발생 시 해당 장비의 데이터 갱신 중단
- 정지된 장비는 STOPPED 상태로 표시
- 모든 장비가 정지하면 프로그램 종료

### 4.3 실시간 데이터 송수신

- WinSock 기반 TCP/IP 소켓 통신 구현
- 클라이언트에서 수신한 데이터 실시간 출력
- 소켓 연결 및 송수신 오류 처리

### 4.4 로그 파일 기록

- 측정값 및 상태 정보를 로그 파일에 기록
- 기존 데이터를 유지하고 새로운 데이터 추가 저장
- `monitoring_log.log` 파일로 관리

## 5. 실행 방법

1. 저장소를 다운로드합니다.
2. Visual Studio에서 `Monitoring-System.slnx` 파일을 엽니다.
3. 솔루션을 빌드합니다.
4. `Simulator.exe`를 실행하여 서버를 시작합니다.
5. `Monitor.exe`를 실행하여 서버에 연결합니다.

## 6. 실행 화면

### 6.1 실행 화면
<img width="1917" height="1007" alt="image" src="https://github.com/user-attachments/assets/18c4ab45-092a-49af-b152-3ec5731b9fe5" />

### 6.2 로그
<img width="917" height="487" alt="image" src="https://github.com/user-attachments/assets/80024262-3429-4d18-9498-5e77677b571a" />

## 7. 문제 해결 과정

### TCP 통신 시 데이터 출력 형식 불일치

문제 발생
- Simulator에서 장비별 데이터를 각각 전송했지만 Monitor에서 일부 장비의 데이터가 한 번에 수신되면서 출력 형식이 일정하지 않은 문제가 발생했습니다.

원인 분석
- send()와 recv()의 호출 횟수가 일치하지 않을 수 있습니다. 이로 인해 여러 장비의 데이터가 한 번에 수신되거나 하나의 데이터가 나누어 수신될 수 있었습니다.

해결 방법
- Simulator에서 장비의 데이터에 개행 문자를 포함하여 전송하고 Monitor에서는 수신할 때마다 추가하던 문구와 개행 문자를 제거했습니다. 이를 통해 수신 횟수와 관계없이 지정한 출력 형식을 유지하도록 개선했습니다.

### 7.1 모듈화 과정에서 발생한 WinSock 헤더 충돌

문제 발생

- 소스코드를 모듈화하는 과정에서 sockaddr, fd_set 등의 구조체와 소켓 관련 함수의 재정의 오류가 발생했습니다.

원인 분석

- Windows.h에서 자동으로 포함되는 winsock.h와 기존에 사용하던 winsock2.h가 충돌하였습니다.

해결 방법

- Windows.h를 포함하기 전에 다음 지시문을 추가했습니다.

  #ifndef WIN32_LEAN_AND_MEAN
  #define WIN32_LEAN_AND_MEAN
  #endif


이를 통해 Windows.h에서 winsock.h가 자동으로 포함되는 것을 방지하여 컴파일 오류를 해결했습니다.

## 8. 향후 개선 사항

- 장비 수를 동적으로 설정 구현(12.27)
- 데이터베이스 연동을 통한 장비별 데이터 저장 및 조회
- 연결 끊김 발생 시 자동 재접속 기능 구현
- 멀티스레드를 활용한 다중 클라이언트 접속 지원
- 정지된 장비의 개별 재가동 기능 추가
- 장비 이상 발생 시 실시간 알림 기능 구현
- GUI 기반 장비 상태 표시 및 데이터 시각화
