#include "Engine.h"

#include "Window.h"
#include "Graphic_Device.h"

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

	return S_OK;
}

_int CEngine::Run()
{
	while (true)
	{
		// 1. 쌓인 메시지를 처리한다. 창이 닫혔으면 나간다.
		if (false == m_pWindow->Pump_Messages())
			break;

		// 2. 창의 크기가 바뀌었으면 백 버퍼를 그 크기에 맞춘다. ( 프레임의 맨 앞이라 아무것도 그리는 중이 아니다. )
		if (true == m_pWindow->Consume_SizeChanged())
		{
			if (FAILED(m_pGraphic_Device->Resize_BackBuffer()))
			{
				MSG_BOX("Failed to Resize : Back Buffer");
				break;
			}
		}
		
		// 3. 갱신은 뒤의 조각에서 여기에 들어온다.

		// 4. 그린다. 지금은 백 버퍼를 한 색으로 지우고 화면에 내보내기만 한다.
		m_pGraphic_Device->Clear_BackBuffer_View(_float4(0.f, 0.f, 1.f, 1.f));

		// 자식이 더 그릴 것을 그 위에 그린다. 엔진의 것은 비어 있다.
		Render();

		m_pGraphic_Device->Present();
	}

	// 5. PostQuitMessage 에 넣은 값이 프로그램의 종료 코드가 된다.
	return m_pWindow->Get_ExitCode();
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
	Safe_Release(m_pGraphic_Device);
	Safe_Release(m_pWindow);
}
