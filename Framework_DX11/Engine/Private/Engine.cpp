#include "Engine.h"

#include "Window.h"
#include "Graphic_Device.h"

HRESULT CEngine::Initialize(const ENGINE_DESC& EngineDesc)
{
	// 1. 창을 만든다.
	m_pWindow = CWindow::Create(EngineDesc);
	if (nullptr == m_pWindow)
		return E_FAIL;

	// 2. 그 창에 그릴 그래픽 장치를 만든다.
	m_pGraphic_Device = CGraphic_Device::Create(m_pWindow->Get_hWnd());
	if (nullptr == m_pGraphic_Device)
		return E_FAIL;

	return S_OK;
}

_int CEngine::Run()
{
	while (true)
	{
		// 1. 쌓인 메시지를 처리한다. 창이 닫혔으면 나간다.
		if (false == m_pWindow->Pump_Messages())
			break;

		// 2. 갱신과 그리기는 다음 조각부터 여기에 들어온다.

		// 3. 그린다. 지금은 백 버퍼를 한 색으로 지우고 화면에 내보내기만 한다.
		m_pGraphic_Device->Clear_BackBuffer_View(_float4(0.f, 0.f, 1.f, 1.f));
		m_pGraphic_Device->Present();
	}

	// 4. PostQuitMessage 에 넣은 값이 프로그램의 종료 코드가 된다.
	return m_pWindow->Get_ExitCode();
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
	Safe_Release(m_pGraphic_Device);
	Safe_Release(m_pWindow);
}
