#include "Engine.h"

#include "Window.h"
#include "Graphic_Device.h"
#include "Timer.h"
#include "Triangle.h"

HRESULT CEngine::Initialize(const ENGINE_DESC& EngineDesc)
{
	// 1. 창을 만든다.
	m_pWindow = CWindow::Create(EngineDesc, this);
	if (nullptr == m_pWindow)
		return E_FAIL;

	// 2. 그 창에 그릴 그래픽 장치를 만든다.
	m_pGraphic_Device = CGraphic_Device::Create(m_pWindow->Get_hWnd());
	if (nullptr == m_pGraphic_Device)
		return E_FAIL;

	// 3. 앞 장과의 간격을 재는 타이머를 만든다.
	m_pTimer = CTimer::Create();
	if (nullptr == m_pTimer)
		return E_FAIL;

	m_pTriangle = CTriangle::Create(m_pGraphic_Device->Get_Device());
	if (nullptr == m_pTriangle)
		return E_FAIL;

	return S_OK;
}

_int CEngine::Run()
{
	// 창 · 장치 · 자식의 준비가 모두 끝난 뒤에만 여기에 온다. 이제부터 그려도 된다.
	m_bCanDraw = true;

	// 1. 쌓인 메시지를 처리한다. 창이 닫혔으면 나간다.
	while (true == m_pWindow->Pump_Messages())
	{
		// 2. 갱신은 뒤의 조각에서 여기에 들어온다.

		// 3. 그린다. 실패했으면 나간다.
		Draw_Frame();

		if (false == m_bCanDraw)
			break;

		// 최대 프레임을 정했으면 남은 시간만큼 쉰다. ( 쉬고 나서 메시지를 읽어야 다음 장이 방금 들어온 입력으로 그려진다. )
		if (0 < m_iMaxFPS)
			m_pTimer->Wait_FrameInterval(1.0 / m_iMaxFPS);
	}

	// 4. 실패해서 나왔거나, 창을 드래그하는 동안 실패한 채 창이 닫혔다. ( 실패를 알리는 상자는 여기 한 곳에서만 띄운다. )
	if (false == m_bCanDraw)
	{
		_tchar szText[64] = {};
		swprintf_s(szText, TEXT("Failed to Draw : CEngine ( 0x%08X )"), (_uint)m_hrDraw);
		MessageBox(nullptr, szText, TEXT("System Message"), MB_OK);
		return 1;
	}

	// 5. PostQuitMessage 에 넣은 값이 프로그램의 종료 코드가 된다.
	return m_pWindow->Get_ExitCode();
}

void CEngine::Draw_Frame()
{
	// 1. 그리면 안 되는 때면 돌아간다. ( 아직 준비 중이거나, 이미 그리는 중이거나, 앞의 장이 실패했다. )
	if (false == m_bCanDraw)
		return;

	// 끝까지 가야 다시 켜진다. 도중에 나가면 꺼진 채 남아 Run이 알아챈다.
	m_bCanDraw = false;

	// 2. 앞 장과의 간격을 잰다. ( 한 장에 한 번만 )
	m_dFrameDelta = m_pTimer->Measure_FrameDelta();

	// 3. 창의 크기가 바뀌었으면 백 버퍼를 그 크기에 맞춘다. ( 맨 앞이라 아무것도 그리는 중이 아니다. )
	if (true == m_pWindow->Consume_SizeChanged())
	{
		m_hrDraw = m_pGraphic_Device->Resize_BackBuffer();
		if (FAILED(m_hrDraw))
			return;
	}

	// 4. 백 버퍼를 한 색으로 지운다.
	m_pGraphic_Device->Clear_BackBuffer_View(m_vClearColor);

	// 5. 삼각형을 그린다.
	m_pTriangle->Render(m_pGraphic_Device->Get_Context());

	// 6. 자식이 더 그릴 것을 그 위에 그린다. 엔진의 것은 비어 있다.
	Render();

	// 7. 화면에 내보낸다. 
	m_hrDraw = m_pGraphic_Device->Present(m_bVSync);
	if (FAILED(m_hrDraw))
		return;

	m_bCanDraw = true;
}

HWND CEngine::Get_hWnd() const
{
	return m_pWindow->Get_hWnd();
}

ID3D11Device* CEngine::Get_Device() const
{
	return m_pGraphic_Device->Get_Device();
}

ID3D11DeviceContext* CEngine::Get_Context() const
{
	return m_pGraphic_Device->Get_Context();
}

CEngine* CEngine::Create(const ENGINE_DESC& EngineDesc)
{
	CEngine* pInstance = new CEngine();

	if (FAILED(pInstance->Initialize(EngineDesc)))
	{
		MSG_BOX("Failed to Created : CEngine");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CEngine::Free()
{
	__super::Free();

	// 만든 순서의 반대로 지운다. ( 사용자가 창을 닫아 여기에 왔다면 창은 이미 없어졌다. )
	Safe_Release(m_pTriangle);
	Safe_Release(m_pTimer);
	Safe_Release(m_pGraphic_Device);
	Safe_Release(m_pWindow);
}
