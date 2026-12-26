// Editor.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include "framework.h"
#include "Editor.h"

#include "Editor_Engine.h"

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
#ifdef _DEBUG
	// 프로그램이 끝날 때 지우지 않은 메모리가 있으면 출력 창에 알려 준다.
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif

	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);
	UNREFERENCED_PARAMETER(nCmdShow);

	// 1. 엔진에 건넬 것을 채운다.
	ENGINE_DESC		EngineDesc{};

	EngineDesc.hInstance	= hInstance;
	EngineDesc.hIcon		= LoadIcon(hInstance, MAKEINTRESOURCE(IDI_EDITOR));
	EngineDesc.pTitle		= TEXT("Editor");
	EngineDesc.iWinSizeX	= 1280;
	EngineDesc.iWinSizeY	= 720;

	// 2. 에디터용 엔진을 만든다. ( 창과 ImGui가 여기서 생긴다. )
	CEngine* pEngine = CEditor_Engine::Create(EngineDesc);
	if (nullptr == pEngine)
		return FALSE;

	// 3. 창이 닫힐 때까지 돈다.
	_int iResult = pEngine->Run();

	// 4. 엔진을 지운다.
	Safe_Release(pEngine);

	return iResult;
}
