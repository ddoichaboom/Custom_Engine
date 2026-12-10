#include "Engine.h"

#include "Window.h"

HRESULT CEngine::Initialize(const ENGINE_DESC& EngineDesc)
{
	// 1. 창을 만든다.
	m_pWindow = CWindow::Create(EngineDesc);
	if (nullptr == m_pWindow)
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
	}

	// 3. PostQuitMessage 에 넣은 값이 프로그램의 종료 코드가 된다.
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

	Safe_Release(m_pWindow);
}
