# Custom_Engine

DirectX로 직접 만드는 게임 엔진입니다. 그래픽스와 HLSL을 공부하면서 한 층씩 쌓아 갑니다.

## 구성

| 폴더 | 내용 |
| --- | --- |
| `Common/` | 두 솔루션이 함께 쓰는 것 (ImGui, 공통 헤더와 매크로) |
| `Framework_DX11/` | DirectX 11 솔루션 |
| `Framework_DX9/` | DirectX 9 솔루션 (비교용, 예정) |

## 빌드 환경

- Visual Studio 2022 (v143), Windows SDK 10
- x64