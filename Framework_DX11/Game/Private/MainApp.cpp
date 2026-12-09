#include "MainApp.h"

HRESULT CMainApp::Initialize()
{
	return S_OK;
}

void CMainApp::Update(_float fTimeDelta)
{
}

HRESULT CMainApp::Render()
{
	return S_OK;
}

CMainApp* CMainApp::Create()
{
	CMainApp* pInstance = new CMainApp();

	// 1. 초기화에 실패하면 만든 것을 지우고 nullptr를 돌려준다.
	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CMainApp");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CMainApp::Free()
{
	__super::Free();
}
