# MainProject (2002년 Windows 채팅/그림판 애플리케이션)

## 프로젝트 개요

이 프로젝트는 2002년 여름에 제작된 Windows 기반의 다기능 애플리케이션입니다. Microsoft Visual C++ 6.0 환경에서 MFC(Microsoft Foundation Classes)를 사용하여 개발되었습니다.

주요 기능은 Winsock API를 이용한 1:1 채팅, 간단한 그림판, 텍스트 파일 뷰어 기능을 하나의 프로그램에서 제공하는 것입니다. 당시의 전형적인 SDI(Single Document Interface)와 다중 뷰(Splitter Window) 구조를 학습할 수 있는 좋은 예제 코드입니다.

## 주요 기능

- **1:1 채팅**: 서버 또는 클라이언트로 작동하여 상대방과 텍스트 메시지를 주고받을 수 있습니다.
- **그림판**: 마우스로 자유롭게 그림을 그릴 수 있으며, 그려진 내용이 상대방에게 실시간으로 전송됩니다. (펜 색상, 굵기 조절 및 지우개 기능 포함)
- **텍스트 뷰어**: 로컬의 `.txt` 파일을 열어서 상대방에게 내용을 공유할 수 있습니다.
- **분할 창 인터페이스**: 하나의 메인 창이 채팅, 그림판, 텍스트 뷰어 영역으로 나뉘어 있어 모든 기능을 동시에 사용할 수 있습니다.

## 기술 스택 및 개발 환경

- **운영체제**: Windows (98/ME/XP 시절에 최적화)
- **IDE**: Microsoft Visual C++ 6.0
- **프레임워크**: MFC (Microsoft Foundation Classes)
- **언어**: C++
- **네트워킹**: Winsock (Windows Sockets API)

## 빌드 및 실행 방법

**주의**: 이 프로젝트는 20년 이상 된 레거시 소프트웨어이므로 현대의 Visual Studio에서는 정상적으로 열리거나 컴파일되지 않을 가능성이 매우 높습니다.

1.  **Microsoft Visual C++ 6.0**이 설치된 구형 Windows 환경(가상 머신 권장, 예: Windows XP)을 준비합니다.
2.  프로젝트의 루트 디렉터리에 있는 `MainProject.dsw` 파일을 Visual C++ 6.0으로 엽니다.
3.  IDE의 `Build` 메뉴에서 `Build MainProject.exe`를 선택하여 프로젝트를 컴파일합니다.
4.  컴파일이 성공하면 `Debug` 또는 `Release` 폴더에 `MainProject.exe` 파일이 생성됩니다.
5.  프로그램을 실행하고 'Startup' 메뉴(단축키: Ctrl+U)를 통해 서버로 시작할지, 클라이언트로 시작할지 선택합니다.
    -   **서버**: 포트 번호 7704로 리스닝을 시작합니다.
    -   **클라이언트**: 접속할 서버의 IP 주소와 포트 번호를 입력합니다.

## 소스코드 구조

-   `MainProject.cpp` / `MainProject.h`: 애플리케이션의 메인 진입점 및 초기화를 담당하는 파일 (MFC의 `CWinApp` 상속).
-   `MainFrm.cpp` / `MainFrm.h`: 메인 프레임 윈도우. 툴바, 상태바, 그리고 여러 View를 담는 분할 창(Splitter)을 생성하고 관리합니다. 또한, 서버/클라이언트 스레드를 생성하고 메시지 처리를 총괄합니다.
-   `WSASocket.cpp` / `WSASocket.h`: Winsock API를 래핑하여 소켓 생성, 연결, 데이터 송수신 등 네트워킹의 핵심 로직을 담당하는 클래스.
-   `Message.cpp` / `Message.h`: 통신에 사용되는 데이터 패킷(메시지)의 구조를 정의하고 관리합니다.
-   **Views**:
    -   `ChatView.cpp` / `ChatView.h`: 채팅 내용이 표시되고, 사용자 입력을 받는 UI 영역.
    -   `PicView.cpp` / `PicView.h`: 마우스 입력을 받아 그림을 그리고, 수신된 그림 데이터를 화면에 표시하는 UI 영역.
    -   `TeditView.cpp` / `TeditView.h`: 텍스트 파일의 내용을 보여주는 UI 영역.
-   `MainProjectDoc.cpp` / `MainProjectDoc.h`: MFC의 Document/View 아키텍처에 따른 데이터 관리 클래스. 파일 열기/저장 등의 로직을 처리합니다.
-   `StartupBox.cpp` / `StartupBox.h`: 프로그램 시작 시 서버/클라이언트 모드를 선택하고 IP/포트 정보를 입력받는 다이얼로그.
