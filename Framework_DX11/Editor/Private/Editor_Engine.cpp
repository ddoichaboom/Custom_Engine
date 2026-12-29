// ImGui 의 헤더가 먼저다. Engine_Defines.h 의 #define new 가 앞에 오면 imgui.h 안의 new 까지 바뀌어 컴파일되지 않는다.
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

#include "Editor_Engine.h"

// 이 선언은 imgui_impl_win32.h 의 #if 0 안에 있어 컴파일러가 건너뛴다. ( Windows.h 를 끌어들이지 않으려고 ) 쓰는 쪽이 직접 적는다.
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

HRESULT CEditor_Engine::Initialize(const ENGINE_DESC& EngineDesc)
{
	// 1. 창과 장치를 먼저 만든다. ImGui는 둘이 있어야 시작할 수 있다.
	if (FAILED(__super::Initialize(EngineDesc)))
		return E_FAIL;

	// 2. ImGui 를 붙인다.
	return Ready_ImGui();
}

_bool CEditor_Engine::Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam)
{
	// 마우스와 키를 ImGui 에 알린다. ( 창을 만드는 동안처럼 ImGui 가 없을 때는 0이 돌아온다. )
	return 0 != ImGui_ImplWin32_WndProcHandler(hWnd, iMessage, wParam, lParam);
}

void CEditor_Engine::Render()
{
	// 1. 배율을 맞추고 ImGui의 한 프레임을 연다.
	Update_Scale();

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	// 2. 무엇을 그릴지 적는다. ( 아직 화면에 그리지 않는다. )
	Draw_StatsPanel();
	
	// 3. 적은 것을 지금 묶여 있는 백 버퍼에 그린다.
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

HRESULT CEditor_Engine::Ready_ImGui()
{
	// 1. ImGui 의 상태를 담는 것 ( 컨텍스트 )을 만든다.
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	// 2. 창끼리 붙일 수 있게 한다. ( 도킹 )
	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;

	// 3. 창과 장치에 잇는다. ( 장치와 컨텍스트는 ImGui 가 스스로 참조를 하나씩 늘린다. )
	if (false == ImGui_ImplWin32_Init(Get_hWnd()))
		return E_FAIL;

	if (false == ImGui_ImplDX11_Init(Get_Device(), Get_Context()))
		return E_FAIL;

	return S_OK;
}

void CEditor_Engine::Update_Scale()
{
	const _float fScale = (_float)GetDpiForWindow(Get_hWnd()) / USER_DEFAULT_SCREEN_DPI;

	if (m_fScale == fScale)
		return;

	m_fScale = fScale;

	// 처음 값에서 다시 곱한다. ( ScaleAllSizes 는 지금 값에 곱하므로, 두 번 부르면 배율이 겹친다. )
	ImGuiStyle Style;

	Style.ScaleAllSizes(fScale);			// 여백과 두께
	Style.FontScaleDpi = fScale;			// 글자

	ImGui::GetStyle() = Style;
}

void CEditor_Engine::Draw_StatsPanel()
{
	// 1. 0.5초 동안의 간격을 모아 평균을 한 번 낸다. ( 첫 장은 간격이 0 이라 세지 않는다. )
	const _double dFrameDelta = Get_FrameDelta();

	if (0.0 < dFrameDelta)
	{
		m_dSampleSeconds += dFrameDelta;
		++m_iSampleCount;
	}

	if (0.5 <= m_dSampleSeconds)
	{
		m_dAverageSeconds = m_dSampleSeconds / m_iSampleCount;
		m_dSampleSeconds = 0.0;
		m_iSampleCount = 0;
	}

	// 2. 처음 뜰 때의 너비만 정한다. ( 글자 크기의 24배. 높이 0 은 내용에 맞춘 다는 뜻이다. )
	ImGui::SetNextWindowSize(ImVec2(24.f * ImGui::GetFontSize(), 0.f), ImGuiCond_FirstUseEver);

	// 3. 패널을 열고 안에 들어갈 것을 적는다. ( Begin 이 false 여도 End 는 꼭 부른다. )
	if (ImGui::Begin("Frame statistics"))
	{
		//  평균이 처음 나오기 전 ( 첫 0.5초 )에는 재는 중이라고 적는다.
		if (0.0 < m_dAverageSeconds)
			ImGui::Text("%.1f FPS | %.2f ms/frame", 1.0 / m_dAverageSeconds, 1000.0 * m_dAverageSeconds);
		else
			ImGui::TextUnformatted("Measuring ... ");

		// 바뀐 색은 다음 장을 지울 때 보인다. 
		_float4 vColor = Get_ClearColor();

		if (ImGui::SliderFloat3("BackGround", &vColor.x, 0.f, 1.f))
			Set_ClearColor(vColor);

		// 수직 동기화를 켜고 끈다. 
		_bool bVSync = Get_VSync();

		if (ImGui::Checkbox("VSync", &bVSync))
			Set_VSync(bVSync);

		// 최대 프레임을 고른다. 0 이면 제한이 없다.
		_int iMaxFPS = Get_MaxFPS();

		ImGui::RadioButton("No Limit", &iMaxFPS, 0);	ImGui::SameLine();
		ImGui::RadioButton("30", &iMaxFPS, 30);			ImGui::SameLine();
		ImGui::RadioButton("60", &iMaxFPS, 60);			ImGui::SameLine();
		ImGui::RadioButton("120", &iMaxFPS, 120);		ImGui::SameLine();
		ImGui::RadioButton("165", &iMaxFPS, 165);		

		Set_MaxFPS(iMaxFPS);
	}
	ImGui::End();	
}

CEditor_Engine* CEditor_Engine::Create(const ENGINE_DESC& EngineDesc)
{
	CEditor_Engine* pInstance = new CEditor_Engine();

	if (FAILED(pInstance->Initialize(EngineDesc)))
	{
		MSG_BOX("Failed to Created : CEditor_Engine");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CEditor_Engine::Free()
{
	// 1. ImGui 를 부모보다 먼저 끝낸다. 부모의 Free 가 장치를 놓기 바로 앞에서 남은 객체를 보고하는데, ImGui 가 장치와 그 자원을 붙들고 있다. 
	//		( 만들다 실패해서 왔을 수도 있어, 만들어진 것만 끝낸다. )
	if (nullptr != ImGui::GetCurrentContext())
	{
		if (nullptr != ImGui::GetIO().BackendRendererUserData)
			ImGui_ImplDX11_Shutdown();

		if (nullptr != ImGui::GetIO().BackendPlatformUserData)
			ImGui_ImplWin32_Shutdown();

		ImGui::DestroyContext();
	}

	// 2. 창과 장치는 부모가 정리한다. 
	__super::Free();
}
