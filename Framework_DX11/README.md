# Framework_DX11

Custom_Engine의 DirectX 11 솔루션입니다.

모듈 구성과 빌드 방법은 [상위 README](../README.md)에 있습니다.

## 구조 설계

### 한 프레임의 순서

루프는 엔진에 한 벌만 두고, 에디터는 `CEngine`을 상속합니다.

`Draw_Frame`은 `final`이라 프레임의 순서는 `CEngine`이 정합니다.

자식은 백 버퍼를 지운 뒤에 불리는 `Render`를 채웁니다.

아래는 `Editor`의 흐름입니다.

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

`m_bCanDraw`가 꺼져 있으면 그리지 않고 돌아갑니다.

`Run`이 시작하기 전에 온 `WM_PAINT`가 여기에 걸립니다.

그리는 동안에는 꺼 두고, 끝까지 성공해야 다시 켭니다.

`Resize_BackBuffer`나 `Present`가 실패하면 꺼진 채 남습니다.

`Run`이 이를 보고 루프를 나와 메시지 상자를 띄우고 종료 코드 1로 끝냅니다.

`WM_PAINT`에서 실패한 것도 같은 길입니다.

실패 없이 창을 닫으면 `WM_QUIT`의 종료 코드로 끝납니다.

### 창과 엔진의 결합

처음에는 창이 엔진을 직접 가리키고 `friend`로 private까지 볼 수 있었습니다.

창이 부탁하는 일은 메시지 먼저 보기(`Handle_Message`)와 한 장 그리기(`Draw_Frame`) 둘뿐입니다.

그래서 둘만 담은 `IWindow_Handler`를 만들었고, 창은 엔진을 이 인터페이스로만 압니다.

반대로 `CEngine`은 `CWindow`를 직접 가집니다.

`CEngine`은 이 인터페이스를 protected로 상속합니다.

밖에서는 `CEngine`을 인터페이스로 바꿔 `Draw_Frame`을 부를 수 없습니다.

창은 받은 메시지를 `Handle_Message`에 먼저 넘깁니다.

다 처리했다고 답하면 `WM_PAINT`여도 그리지 않습니다.

### 드래그 중 그리기

테두리를 드래그하는 동안에는 Windows가 자체 루프를 돌아 `Run`이 멈춥니다.

새로 그리지 않으니 옛 그림이 늘어나 보였습니다.

`CEngine::Run`뿐 아니라 `CWindow`의 `WM_PAINT`에서도 `Draw_Frame`을 부르게 했습니다.

`WM_SIZE`는 표시만 하고, 백 버퍼는 프레임 맨 앞에서 다시 만듭니다.

아무것도 그리는 중이 아니라 뷰를 놓아도 안전하고, 쏟아지는 `WM_SIZE`가 프레임당 한 번으로 모입니다.

그 뒤에도 화면이 좌우로 떨리고 가장자리에 흰 띠가 보였습니다.

#### 떨림

창과 백 버퍼의 크기가 잠깐 다를 때 옛 그림을 늘려 보여서 생겼습니다.

스왑 체인을 `DXGI_SCALING_NONE`으로 정해 없앴습니다.

#### 흰 띠

그림이 닿기 전의 자리를 창의 배경 붓이 칠한 것이었습니다.

붓을 빨간색으로 바꾸니 띠가 빨갛게 나와 원인을 확인했습니다.

붓을 검은색으로 바꿨습니다.

붓을 비우는 방법은 앱이 배경을 직접 지워야 해서, 비우기만 했을 때는 흰 띠가 그대로였습니다.

#### 남은 한계

- 띠의 색만 바뀌었고 두께는 그대로입니다.
- 창의 크기가 바뀔 때마다 백 버퍼를 다시 만들고, Windows가 배경을 한 번 칠합니다.
- 크기를 바꾸지 않고 옮기기만 할 때는 새로 그리지 않을 수 있습니다.

### 프레임 타이머와 속도 제한

프레임 간격은 `Run`이 아니라 `Draw_Frame`에서 잽니다.

드래그 중에는 `Run`이 멈추고 `WM_PAINT`가 그리기 때문입니다.

통계 패널은 0.5초 동안 모은 평균을 FPS와 ms로 보여 줍니다.

FPS끼리 평균 내지 않고 초를 더해 장 수로 나눕니다.

수직 동기화(처음에는 켬)와 최대 프레임(처음에는 제한 없음)은 따로 동작합니다.

낮은 쪽이 속도를 정하므로 둘을 견주는 코드가 없습니다.

최대 프레임의 기다리기는 `Run`의 한 바퀴 끝에 있고, 값이 0이면 기다리지 않습니다.

쉬고 나서 메시지를 읽어야 다음 장이 방금 들어온 입력으로 그려집니다.

남은 시간을 한 번에 쉬었을 때는 120 설정에서 제한을 넘었습니다.

지금은 시계를 보며 2ms 넘게 남았을 때만 `Sleep(1)`로 쉽니다.

`Sleep(1)`이 1ms 가까이에서 깨도록 `CTimer`가 `Create`에서 `timeBeginPeriod(1)`을 부르고, `Free`에서 `timeEndPeriod(1)`로 되돌립니다.

#### 남은 한계

- 마지막 2ms는 쉬지 않고 시계를 봅니다.
- 주사율이 고른 숫자로 나누어떨어지지 않으면 장마다 화면에 머무는 시간이 조금 다릅니다.
- 드래그 중에는 `Run`이 멈춰 있어 최대 프레임 제한이 걸리지 않습니다.
- 수직 동기화는 드래그 중 `WM_PAINT`에서 내보낼 때도 적용됩니다.

## 코드 안내

`CEngine`의 `IWindow_Handler` 상속은 protected이고, 표의 나머지 상속은 public입니다.

| 클래스 | 부모 | 역할 |
| --- | --- | --- |
| `CBase` | 없음 (추상) | 참조 수로 수명 관리. 참조 수가 0인 상태(처음 만든 상태 포함)에서 `Release`하면 `Free` 뒤에 `delete`. `Free`는 protected |
| `IWindow_Handler` | 없음 (인터페이스) | 창이 부탁하는 일의 목록 |
| `CEngine` | `CBase`, `IWindow_Handler` | 창 · 장치 · 타이머를 가지고 루프를 실행. 배경색, 수직 동기화, 최대 프레임은 자식에게 protected 함수로만 공개 |
| `CEditor_Engine` (final) | `CEngine` | ImGui를 붙이고 통계 패널에서 배경색, 수직 동기화, 최대 프레임을 변경 |
| `CWindow` (final) | `CBase` | 창 하나를 만들고 메시지를 처리 |
| `CGraphic_Device` (final) | `CBase` | 장치, 컨텍스트, 스왑 체인, 백 버퍼의 렌더 타깃 뷰 |
| `CTimer` (final) | `CBase` | 프레임 간격 측정과 정한 간격까지 기다리기 |
| `CMainApp` (final) | `CBase` | `Game` 모듈의 진입 클래스. `Launcher`가 생성 |

코드는 [Editor.cpp](Editor/Default/Editor.cpp) → [Engine.cpp](Engine/Private/Engine.cpp) → [Editor_Engine.cpp](Editor/Private/Editor_Engine.cpp) 순서로 읽기를 권합니다.

<details>
<summary><b>처음 열 때 알 것</b></summary>

실행에 필요한 것은 [상위 README](../README.md#빌드와-도구)의 빌드 환경에 있습니다.

ImGui 헤더는 엔진 헤더보다 먼저 포함합니다.

`Engine_Defines.h`의 `#define new`가 앞에 오면 `imgui.h`가 컴파일되지 않습니다.

`Editor`를 `Debug`로 실행하면 D3D11 디버그 레이어가 켜지고, 종료할 때 남은 장치 객체를 출력 창에 보고합니다.

장치 한 줄만 나오면 정상입니다.

`Launcher`는 장치를 만들지 않습니다.

Per-Monitor V2 선언([Editor.manifest](Editor/Default/Editor.manifest))은 `Editor`에만 있습니다.

</details>
