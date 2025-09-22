# MainProject 크로스플랫폼 마이그레이션 작업 목록

이 문서는 2002년 MFC 프로젝트를 현대적인 C++ 및 크로스플랫폼 프레임워크로 전환하기 위한 작업 목록을 정의합니다.

---

### 1단계: 빌드 시스템 전환 및 코드 정리

- [ ] **CMake** 빌드 시스템 도입 (`CMakeLists.txt` 파일 생성)
- [ ] 모든 소스 파일을 `CMakeLists.txt`에 추가하여 최소한의 컴파일이 가능한 상태로 만들기 (Windows 환경에서 먼저 진행)
- [ ] `.geminiignore`, `readme.md`, `tasks.md` 등 프로젝트 관리 파일 추가 및 커밋
- [x] 전처리기 헤더를 `stdafx.h`에서 `pch.h`로 변경
=> [x] `iostream.h` -> `iostream` 등 오래된 헤더를 표준 헤더로 변경

---

### 2단계: 아키텍처 분리 (Interface-Implementation)

- [ ] **네트워킹 인터페이스 정의** (`INetworkService.h`)
- [ ] **UI 뷰 인터페이스 정의** (`IApplicationView.h`)
- [ ] **그래픽 렌더러 인터페이스 정의** (`IGraphicsRenderer.h`)
- [ ] 기존 `CMainFrame`의 네트워킹 로직을 `WinsockNetworkService` 클래스로 분리 (INetworkService 구현)
- [ ] 기존 `CPicView`의 GDI 렌더링 로직을 `GdiGraphicsRenderer` 클래스로 분리 (IGraphicsRenderer 구현)
- [ ] 핵심 데이터 처리 로직(메시지 파싱, 그림 좌표 관리)을 별도의 컨트롤러 클래스로 분리

---

### 3단계: 크로스플랫폼 라이브러리 도입 및 구현

- [ ] UI 프레임워크로 **Qt** 추가 (CMake를 통해 연동)
- [ ] 네트워킹 라이브러리로 **Boost.Asio** 추가 (CMake를 통해 연동)
- [ ] `QtApplicationView` 클래스 작성 (IApplicationView 구현)
- [ ] `AsioNetworkService` 클래스 작성 (INetworkService 구현)
- [ ] `QtGraphicsRenderer` 클래스 작성 (IGraphicsRenderer 구현, Qt의 QPainter 사용)

---

### 4단계: 최종 통합 및 테스트

- [ ] 분리된 핵심 로직과 새로운 Qt/Asio 구현체를 통합
- [ ] Windows에서 빌드 및 기능 테스트
- [ ] Linux에서 빌드 및 기능 테스트
- [ ] `readme.md`에 새로운 빌드 방법 (CMake 사용법) 업데이트