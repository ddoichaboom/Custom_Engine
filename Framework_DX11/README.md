# Framework_DX11

Custom_Engine의 DirectX 11 솔루션입니다.
모듈 구성, 빌드 환경, 빌드 순서, `UpdateLib.bat`은 [상위 README](../README.md)에 있고, 여기서는 코드를 읽을 때 필요한 것을 적습니다.

## 지금 되는 것

실행 파일 둘의 상태가 다릅니다.
DirectX로 그려지는 화면을 보려면 `Editor`를 시작 프로젝트로 두고 실행합니다.

| 실행 파일 | 화면에 나오는 것 | 도는 코드 |
| --- | --- | --- |
| `Editor` | 한 색으로 지운 배경 위의 ImGui 패널 | `CEditor_Engine` (`CEngine`을 상속) |
| `Launcher` | Win32 창 (DirectX로 그리는 것 없음) | Visual Studio 기본 템플릿의 창과 자체 메시지 루프. `CEngine`을 쓰지 않고, 루프에서 부르는 `CMainApp`의 `Update` · `Render`는 비어 있습니다 |

`Editor`에서 되는 것은 다음과 같습니다.

- 창과 D3D11 장치를 만듭니다. 수직 동기화는 켜고 끌 수 있고 처음에는 켜져 있으며, 최대 프레임은 처음에 제한이 없습니다.
- "Frame statistics" 패널이 0.5초 평균 FPS와 ms를 보여 주고, 막대로 배경색을 바꿉니다. 수직 동기화와 최대 프레임도 이 패널에서 바꿉니다.
- 창의 크기가 바뀌면 백 버퍼를 다시 만들고, 테두리를 드래그하는 동안에도 `WM_PAINT`에서 그립니다. 크기 변화 없이 창을 옮기기만 할 때는 새로 그리지 않을 수 있습니다.
- 모니터 배율(Per-Monitor V2, [Editor.manifest](Editor/Default/Editor.manifest))에 맞춰 창, 글자, 여백의 크기를 정합니다. 이 선언은 `Editor`에만 있습니다.

## 폴더와 빌드 순서

```
Framework_DX11/
├─ Engine/    Default · Private · Public   (DLL)
├─ Game/      Default · Private · Public   (DLL)
├─ Editor/    Default · Private            (실행 파일)
└─ Launcher/  Default                      (실행 파일)
```

- 실행 파일 모듈 둘(`Editor`, `Launcher`)은 진입점 코드도 `Default`에 둡니다.
- `Editor`는 `Game.lib`을 링크하지만 코드에서 `Game`을 쓰지는 않습니다.
- 빌드 순서는 `.vcxproj`의 프로젝트 참조가 아니라 `.sln`의 프로젝트 종속성이 정합니다.
- 밖에 내보내는 헤더는 `Engine/Public`에 둡니다. 창, 장치, 타이머의 헤더는 `Engine/Private`에 있어 `Engine` 안에서만 씁니다.
- 공개 헤더는 `d3d11.h`를 포함하지 않고, 필요한 타입의 이름만 선언합니다.

## 주요 클래스

`CEngine`의 `IWindow_Handler` 상속은 protected이고, 표의 나머지 상속은 public입니다.

| 클래스 | 부모 | 역할 |
| --- | --- | --- |
| `CBase` | 없음 (추상) | 참조 수로 수명을 관리합니다. 참조 수가 0인 상태(처음 만든 상태 포함)에서 `Release`하면 `Free` 뒤에 `delete`합니다 |
| `IWindow_Handler` | 없음 (인터페이스) | 창이 부탁하는 일 둘, `Handle_Message`와 `Draw_Frame` |
| `CEngine` | `CBase`, `IWindow_Handler` | 창 · 장치 · 타이머를 가지고 루프와 프레임 순서를 정합니다. 자식은 `Render`와 `Handle_Message`를 채웁니다. 수직 동기화와 최대 프레임 값을 가지며 자식에게는 protected 함수로만 엽니다 |
| `CEditor_Engine` (final) | `CEngine` | ImGui를 붙이고 통계 패널을 그립니다. 수직 동기화와 최대 프레임을 이 패널에서 바꿉니다. `Engine` 모듈은 ImGui를 모릅니다 |
| `CWindow` (final) | `CBase` | 창 하나를 만들고 메시지를 처리합니다. 창은 엔진을 `IWindow_Handler`로만 알고, `CEngine`은 `CWindow`를 직접 가집니다 |
| `CGraphic_Device` (final) | `CBase` | 장치, 컨텍스트, 스왑 체인, 백 버퍼의 렌더 타깃 뷰를 가집니다 |
| `CTimer` (final) | `CBase` | 앞 프레임과 이번 프레임 사이의 초를 잽니다. 정한 간격이 찰 때까지 기다리기도 합니다 |
| `CMainApp` (final) | `CBase` | `Game` 모듈의 진입 클래스. `Launcher`가 만듭니다 |

## 한 프레임의 흐름 (Editor)

`Draw_Frame`을 부르는 곳은 둘입니다. `CEngine::Run`의 루프가 한 바퀴마다 부르고, `CWindow`도 `WM_PAINT`를 받을 때마다 부릅니다. 테두리를 드래그해 Windows의 자체 루프가 도는 동안에는 `Run`이 멈춰 있어 `WM_PAINT`만 그립니다.

```mermaid
flowchart TD
    Run["CEngine::Run 루프"] --> Guard["m_bCanDraw 확인"]
    Paint["CWindow의 WM_PAINT"] --> Guard
    Guard --> Time["프레임 간격 재기"]
    Time -- "창 크기가 바뀌었으면" --> Resize["Resize_BackBuffer"]
    Time -- "그대로면" --> Clear["백 버퍼 지우기"]
    Resize --> Clear
    Clear --> Render["Render: ImGui 그리기"]
    Render --> Present["Present"]
    Present -- "Run에서 불렀고, 성공했고, 최대 프레임이 0이 아니면" --> Wait["Run: Wait_FrameInterval"]
```

- `m_bCanDraw`가 꺼져 있으면 그리지 않고 돌아갑니다. `Run`이 시작하기 전에 온 `WM_PAINT`가 여기에 걸립니다.
- 그리는 동안 `m_bCanDraw`를 꺼 두고, 끝까지 성공해야 다시 켭니다.
- `Resize_BackBuffer`나 `Present`가 실패하면 꺼진 채 남습니다. `Run`이 이를 보고 루프를 나와 메시지 상자를 띄우고 종료 코드 1로 끝냅니다. `WM_PAINT`에서 실패한 것도 같은 길입니다.
- 실패 없이 창을 닫으면 `WM_QUIT`의 종료 코드로 끝납니다.
- `WM_PAINT`는 `Handle_Message`가 먼저 보고, 다 처리했다고 답하면 그리지 않습니다.
- `Draw_Frame`은 `final`입니다. 프레임의 순서는 `CEngine`이 정합니다.
- 기다리기는 `Draw_Frame` 안이 아니라 `Run`의 한 바퀴 끝에 있고, 최대 프레임이 0이면 기다리지 않습니다.
- 창을 드래그하는 동안에는 `Run`이 멈춰 있어 최대 프레임 제한이 걸리지 않습니다. 수직 동기화 설정은 `WM_PAINT`에서 내보낼 때도 그대로 적용됩니다.

## 설계에서 정한 것

| 정한 것 | 이유 |
| --- | --- |
| 에디터가 `CEngine`을 상속 | 루프를 엔진에 한 벌만 두기 위해서입니다 |
| 창은 엔진 대신 `IWindow_Handler`를 가짐 | `friend`로 엔진의 private까지 보던 결합을 끊었습니다. 상속이 protected라 밖에서는 `CEngine`을 이 인터페이스로 바꿔 `Draw_Frame`을 부를 수 없습니다 |
| `WM_SIZE`는 표시만 하고, 백 버퍼는 프레임 맨 앞에서 다시 생성 | 아무것도 그리는 중이 아닌 자리라 뷰를 놓아도 안전하고, 드래그 중 쏟아지는 `WM_SIZE`가 프레임당 한 번으로 모입니다 |
| 스왑 체인은 `DXGI_SCALING_NONE`, 창 배경 붓은 검은색 | 옛 그림이 늘어나며 생기던 떨림을 없애고, 그림이 닿기 전의 띠를 덜 거슬리게 합니다. 띠의 두께는 그대로입니다 |
| 시간은 `Run`이 아니라 `Draw_Frame`에서 측정 | 드래그 중에는 `Run`이 멈추고 `WM_PAINT`가 그리기 때문입니다 |
| 최대 프레임과 수직 동기화를 따로 두고, 낮은 쪽이 속도를 정함 | 고른 숫자가 늘 듣고, 둘을 견주는 코드가 필요 없습니다 |
| 최대 프레임의 기다리기는 시계를 보고 끝내고, 2ms 넘게 남았을 때만 `Sleep(1)`로 쉼 | 숫자가 정확하면서 남는 시간을 다른 일에 내줍니다. 마지막 2ms는 쉬지 않고 시계를 봅니다 |
| ImGui는 서브모듈이 아닌 복사본 | 클론만 하면 바로 빌드됩니다. 대신 판은 손으로 올립니다 |

## 처음 열 때 알아 둘 것

- ImGui는 `v1.93.1-docking`이며 [`Common/ImGui`](../Common/ImGui/)에 있습니다 ([라이선스](../Common/ImGui/LICENSE.txt)).
- ImGui 헤더는 엔진 헤더보다 먼저 포함합니다. `Engine_Defines.h`의 `#define new`가 앞에 오면 `imgui.h`가 컴파일되지 않습니다.
- [빌드 환경](../README.md)의 Graphics Tools가 없으면 `Editor`의 `Debug` 실행에서 D3D11 장치를 만들지 못해 실행되지 않습니다.
- `Editor`를 `Debug`로 실행하면 D3D11 디버그 레이어가 켜지고(`Launcher`는 장치를 만들지 않습니다), 종료할 때 남은 장치 객체를 출력 창에 보고합니다. 장치 한 줄만 나오면 정상입니다.
- 코드를 읽는 순서는 [Editor.cpp](Editor/Default/Editor.cpp) → [Engine.cpp](Engine/Private/Engine.cpp) → [Editor_Engine.cpp](Editor/Private/Editor_Engine.cpp)를 권합니다.
