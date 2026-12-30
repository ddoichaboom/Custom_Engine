<div align="center">

# Custom_Engine

C++와 DirectX 11로 직접 만드는 개인 게임 엔진

`C++` · `DirectX 11` · `Win32` · `Dear ImGui`

**2026.12.09 ~ 진행 중** · **개인 프로젝트** · **4개 모듈** `Engine / Game / Launcher / Editor`

</div>

엔진과 에디터, 셰이더를 직접 개발하며 그래픽스 전반을 이해하고, 이를 바탕으로 최종적으로 게임과 게임에 필요한 기능을 만드는 것이 목표입니다.

## 구조 설계

```mermaid
flowchart TD
    Editor["Editor (실행 파일)"] --> Engine["Engine (DLL)"]
    Launcher["Launcher (실행 파일)"] --> Engine
    Launcher --> Game["Game (DLL)"]
    Editor -.-> Game
    Game --> Engine
    Editor --> ImGui["Dear ImGui"]
    Engine --> DX["DirectX 11"]
```

### 모듈과 의존 방향

실행 파일마다 거의 같은 창 코드를 따로 들지 않도록, 창과 메시지 루프를 `Engine`에 두었습니다.

`Editor`가 이를 쓰고, `Launcher`는 아직 자체 창 코드를 씁니다.

제목, 크기, 아이콘은 실행 파일이 `ENGINE_DESC`로 건넵니다.

엔진은 특정 실행 파일을 알지 않고, 특정 게임의 코드도 넣지 않습니다.

`Editor`는 `Game.lib`을 링크하지만 코드에서 쓰지는 않습니다(점선).

### DirectX 11 타입의 경계

`Engine`의 공개 헤더는 `d3d11.h`를 포함하지 않고 필요한 타입의 이름만 선언합니다.

장치 클래스는 `Engine/Private`에 둡니다.

장치와 컨텍스트는 `CEngine`을 상속한 쪽에만 protected 함수로 빌려줍니다.

공개 헤더가 포함하는 DirectX 헤더는 벡터 같은 수학 타입이 든 `DirectXMath.h`뿐입니다.

### ImGui는 에디터에만

`Engine`은 ImGui를 모릅니다.

에디터는 `CEngine`을 상속해 프레임의 그리기 단계와 창 메시지에만 끼어듭니다.

모니터 배율도 같은 경계로 나눴습니다.

창의 크기는 엔진의 `CWindow`가 맞추고, 글자와 여백은 에디터가 맞춥니다.

### 프레임과 창

- [한 프레임의 순서](Framework_DX11/README.md#한-프레임의-순서)
  - 순서는 엔진이 정하고, 자식은 `Render`를 채웁니다.
- [창과 엔진의 결합](Framework_DX11/README.md#창과-엔진의-결합)
  - 창은 엔진 대신 `IWindow_Handler`만 압니다.
- [드래그 중 그리기](Framework_DX11/README.md#드래그-중-그리기)
  - 창을 드래그할 때의 늘어남과 떨림을 없앤 과정입니다.
- [프레임 타이머와 속도 제한](Framework_DX11/README.md#프레임-타이머와-속도-제한)
  - 수직 동기화와 최대 프레임을 따로 둡니다.

## 코드 안내

| 모듈 | 종류 | 하는 일 |
| --- | --- | --- |
| `Engine` | DLL | 창, 장치, 타이머, 프레임 루프 |
| `Game` | DLL | 게임 쪽 코드 |
| `Launcher` | 실행 파일 | 게임을 띄우는 진입점 |
| `Editor` | 실행 파일 | 툴을 띄우는 진입점 |

클래스 구성과 코드를 읽는 순서는 [Framework_DX11의 코드 안내](Framework_DX11/README.md#코드-안내)에 있습니다.

## 빌드와 도구

<details>
<summary><b>실행과 빌드</b></summary>

1. `Framework_DX11/Framework_DX11.sln`을 엽니다.
2. 구성을 `Debug` · `x64`로 두고 솔루션을 빌드합니다.
3. `Editor`를 시작 프로젝트로 두고 실행합니다.

빌드는 `Engine` → `Game` → `Launcher` · `Editor` 순서입니다.

이 순서는 `.vcxproj`의 프로젝트 참조가 아니라 `.sln`의 프로젝트 종속성이 정합니다.

DirectX로 그리는 화면은 `Editor`에서 나옵니다.

`Launcher`는 창만 열리고 DirectX로 그리지 않으며, `CEngine`을 쓰지 않습니다.

DLL 모듈을 빌드하면 `UpdateLib.bat`이 헤더와 가져오기 라이브러리를 `EngineSDK` · `GameSDK`로 복사합니다.

DLL은 실행 파일이 있는 `Launcher/Bin` · `Editor/Bin`으로 복사합니다.

</details>

<details>
<summary><b>빌드 환경</b></summary>

- Visual Studio 2022 (v143), Windows SDK 10
- x64, C++17

`Editor`를 `Debug`로 실행하려면 Windows 선택적 기능 Graphics Tools(그래픽 도구)가 필요합니다.

없으면 D3D11 장치를 만들지 못해 실행되지 않습니다.

</details>

<details>
<summary><b>폴더</b></summary>

```
Custom_Engine/
├─ Common/
│  └─ ImGui/
│     └─ backends/
└─ Framework_DX11/
   ├─ Engine/     Default · Private · Public
   ├─ Game/       Default · Private · Public
   ├─ Editor/     Default · Private
   └─ Launcher/   Default
```

`Default`에는 프로젝트 파일, `Public`에는 밖에 내보내는 헤더, `Private`에는 구현과 안에서만 쓰는 헤더를 둡니다.

실행 파일 모듈은 진입점 코드도 `Default`에 둡니다.

공통 헤더와 매크로는 `Engine/Public`에 있습니다.

`Common`은 솔루션끼리 함께 쓰려고 둔 폴더입니다.

비교용 `Framework_DX9` 솔루션은 예정입니다.

`Bin`, `EngineSDK`, `GameSDK`는 빌드하면 생기며 커밋하지 않습니다.

</details>

<details>
<summary><b>사용한 도구</b></summary>

Dear ImGui `v1.93.1-docking`을 [`Common/ImGui`](Common/ImGui/)에 두었습니다.

MIT 라이선스입니다([LICENSE.txt](Common/ImGui/LICENSE.txt)).

서브모듈이 아닌 복사본입니다.

클론만 하면 바로 빌드되게 하려는 것이고, 대신 판은 손으로 올립니다.

</details>
