# Custom_Engine

DirectX로 직접 만드는 게임 엔진입니다. 그래픽스와 HLSL을 공부하면서 한 층씩 쌓아 갑니다.

엔진은 창과 D3D11 장치를 만들고 프레임 루프를 돌며, 창의 크기가 바뀌거나 테두리를 드래그할 때도 화면을 다시 그립니다.
`Editor`는 그 위에 ImGui를 얹고, 모니터 배율에 맞춰 창과 글자의 크기를 정합니다.

## 구성

| 폴더 | 내용 |
| --- | --- |
| `Common/` | 두 솔루션이 함께 쓰려고 둔 것 (ImGui) |
| `Framework_DX11/` | DirectX 11 솔루션. 클래스, 프레임 흐름, 설계는 [Framework_DX11/README.md](Framework_DX11/README.md)에 있습니다 |
| `Framework_DX9/` | DirectX 9 솔루션 (비교용, 예정) |

## 모듈 (Framework_DX11)

| 모듈 | 종류 | 하는 일 | 기대는 것 |
| --- | --- | --- | --- |
| `Engine` | DLL | 엔진 기능. 특정 게임의 코드는 넣지 않습니다 | DirectX |
| `Game` | DLL | 게임 쪽 코드 | `Engine` |
| `Launcher` | 실행 파일 | 게임을 띄우는 진입점 | `Engine` · `Game` |
| `Editor` | 실행 파일 | 툴을 띄우는 진입점 | `Engine` · `Game` |

- 모듈은 `Default`(프로젝트 파일), `Public`(밖에 내보내는 헤더), `Private`(구현과 안에서만 쓰는 헤더) 가운데 필요한 폴더만 둡니다. 모듈별 배치는 [Framework_DX11/README.md](Framework_DX11/README.md)에 있습니다.
- 공통 헤더와 매크로는 `Framework_DX11/Engine/Public`에 있습니다.
- `Bin`은 빌드하면 생기는 출력 폴더라 커밋하지 않습니다.
- DLL 모듈을 빌드하면 `UpdateLib.bat`이 헤더와 가져오기 라이브러리를 `EngineSDK` · `GameSDK`로, DLL을 실행 파일 옆으로 복사합니다.

## 빌드 환경

- Visual Studio 2022 (v143), Windows SDK 10
- x64, C++17
- `Editor`를 `Debug`로 실행하려면 Windows 선택적 기능 Graphics Tools(그래픽 도구)가 필요합니다.

## 빌드와 실행

1. `Framework_DX11/Framework_DX11.sln`을 엽니다.
2. 구성을 `Debug` · `x64`로 두고 솔루션을 빌드합니다. `Engine` → `Game` → `Launcher` · `Editor` 순서로 빌드됩니다.
3. `Editor`를 시작 프로젝트로 두고 실행합니다. `Launcher`는 창만 열리고 DirectX로 그리는 것은 없습니다.
