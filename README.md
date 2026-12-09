# Custom_Engine

DirectX로 직접 만드는 게임 엔진입니다. 그래픽스와 HLSL을 공부하면서 한 층씩 쌓아 갑니다.

## 구성

| 폴더 | 내용 |
| --- | --- |
| `Common/` | 두 솔루션이 함께 쓰는 것 (ImGui, 공통 헤더와 매크로) |
| `Framework_DX11/` | DirectX 11 솔루션 |
| `Framework_DX9/` | DirectX 9 솔루션 (비교용, 예정) |

## 모듈 (Framework_DX11)

| 모듈 | 종류 | 하는 일 | 기대는 것 |
| --- | --- | --- | --- |
| `Engine` | DLL | 엔진 기능. 특정 게임의 코드는 넣지 않습니다 | DirectX |
| `Game` | DLL | 게임 쪽 코드 | `Engine` |
| `Launcher` | 실행 파일 | 게임을 띄우는 진입점 | `Engine` · `Game` |
| `Editor` | 실행 파일 | 툴을 띄우는 진입점 | `Engine` · `Game` |

- 모듈마다 `Bin`(출력) · `Default`(프로젝트 파일) · `Public`(헤더) · `Private`(구현)으로 나눕니다.
- DLL 모듈을 빌드하면 `UpdateLib.bat`이 헤더와 가져오기 라이브러리를 `EngineSDK` · `GameSDK`로, DLL을 실행 파일 옆으로 복사합니다.

## 빌드 환경

- Visual Studio 2022 (v143), Windows SDK 10
- x64, C++17

## 빌드와 실행

1. `Framework_DX11/Framework_DX11.sln`을 엽니다.
2. 구성을 `Debug` · `x64`로 두고 솔루션을 빌드합니다. `Engine` → `Game` → `Launcher` · `Editor` 순서로 빌드됩니다.
3. `Launcher`를 시작 프로젝트로 두고 실행합니다.