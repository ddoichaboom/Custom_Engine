#include "Window.h"
#include "Window_Handler.h"

// 창 클래스의 이름. 등록할 때와 창을 만들 때 같은 이름을 써야 한다.
static const _tchar*	g_pWindowClassName = TEXT("Custom_Engine_Window");

// 창이 하나뿐이라, 그 창의 객체를 가리키는 포인터 하나로 찾는다.
// ( 창이 둘 이상이 되면 창 목록을 든 주인을 가리키게 하고, 목록에서 찾는다 )
static CWindow*			g_pWindow = { nullptr };

HRESULT CWindow::Initialize(const ENGINE_DESC& EngineDesc, IWindow_Handler* pHandler)
{
	m_pHandler	= pHandler;
	m_hInstance = EngineDesc.hInstance;

	// 1. 창 클래스를 등록한다. ( 이 종류의 창에 온 메시지는 WndProc 이 받는다 )
	WNDCLASSEX		WndClass{};

	WndClass.cbSize			= sizeof(WNDCLASSEX);					// 구조체의 크기
	WndClass.style			= CS_HREDRAW | CS_VREDRAW;				// 다시 그리는 조건. 너비나 높이가 바뀌면 ( 줄어들 때도 ) WM_PAINT 가 온다.
	WndClass.lpfnWndProc	= WndProc;								// 창 프로시저의 주소
	WndClass.hInstance		= m_hInstance;							// 창 클래스의 주인인 모듈
	WndClass.hIcon			= EngineDesc.hIcon;						// 아이콘. nullptr 이면 Windows 의 기본 아이콘
	WndClass.hCursor		= LoadCursor(nullptr, IDC_ARROW);		// 커서 모양
	WndClass.hbrBackground	= (HBRUSH)GetStockObject(BLACK_BRUSH);	// 배경을 지우는 붓. 드래그할 때 그림이 닿기 전의 자리를 칠한다. ( 비우면 앱이 직접 지워야 한다. )
	WndClass.lpszMenuName	= nullptr;								// 기본 메뉴. nullptr 이면 메뉴 줄이 없다
	WndClass.lpszClassName	= g_pWindowClassName;					// 창 클래스의 이름 ( CreateWindow 에 같은 이름을 준다 )

	if (0 == RegisterClassEx(&WndClass))
		return E_FAIL;

	// 2. 창을 만든다. ( 아직 화면에 보이지 않는다. 크기는 3번에서 정한다. )

	// CreateWindow 가 돌아오기 전에 이미 메시지가 온다. 그래서 부르기 전에 적어 둔다.
	g_pWindow = this;

	m_hWnd = CreateWindow(g_pWindowClassName, EngineDesc.pTitle, WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, 0, CW_USEDEFAULT, 0,
		nullptr, nullptr, m_hInstance, nullptr);

	if (nullptr == m_hWnd)
		return E_FAIL;

	// 3. 클라이언트 영역이 원하는 크기가 되도록 창 전체의 크기를 구한다. ( 제목 표시줄과 테두리만큼 커진다 )
	//	 배율은 창이 놓인 모니터의 것이라, 창을 만든 뒤에야 물을 수 있다. ( 96이 100%, 144가 150% )
	const	_uint		iDpi = GetDpiForWindow(m_hWnd);
	RECT				rcWindow = { 0, 0,
							MulDiv(EngineDesc.iWinSizeX, iDpi, USER_DEFAULT_SCREEN_DPI),
							MulDiv(EngineDesc.iWinSizeY, iDpi, USER_DEFAULT_SCREEN_DPI) };

	AdjustWindowRectExForDpi(&rcWindow, WS_OVERLAPPEDWINDOW, FALSE, 0, iDpi);

	SetWindowPos(m_hWnd, nullptr, 0, 0,
			rcWindow.right - rcWindow.left, rcWindow.bottom - rcWindow.top,
			SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

	// 4. 화면에 보인다.
	ShowWindow(m_hWnd, SW_SHOWDEFAULT);
	UpdateWindow(m_hWnd);

	// 5. 창을 만들고 보이는 동안 WM_SIZE 가 이미 왔다. 처음 크기는 스왑 체인을 만들 때 창에서 읽으므로 표시를 지워 둔다.
	m_bSizeChanged = false;

	return S_OK;
}

_bool CWindow::Pump_Messages()
{
	MSG Msg{};

	// 큐가 빌 때까지 꺼낸다. (if 로 하나씩만 꺼내면 메시지가 밀린다. )
	while (PeekMessage(&Msg, nullptr, 0, 0, PM_REMOVE))
	{
		// WM_QUIT은 창 프로시저로 가지 않는다. 꺼낸 자리에서 직접 본다.
		if (WM_QUIT == Msg.message)
		{
			m_iExitCode = (_int)Msg.wParam;
			return false;
		}

		TranslateMessage(&Msg);
		DispatchMessage(&Msg);
	}

	return true;
}

_bool CWindow::Consume_SizeChanged()
{
	// 표시를 돌려주고 지운다. ( 한 번 바뀐 것을 한 번만 처리하게 )
	const _bool bSizeChanged = m_bSizeChanged;

	m_bSizeChanged = false;

	return bSizeChanged;
}

LRESULT CALLBACK CWindow::WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam)
{
	// 창 객체를 찾아 그 객체의 함수로 넘긴다.
	if (nullptr != g_pWindow)
		return g_pWindow->Handle_Message(hWnd, iMessage, wParam, lParam);

	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}

LRESULT CWindow::Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam)
{
	// 1. 에디터( ImGui )가 먼저 본다. 다 처리했다고 하면 여기서 끝낸다.
	if (true == m_pHandler->Handle_Message(hWnd, iMessage, wParam, lParam))
		return true;

	// 2. 창이 할 일을 한다.
	switch (iMessage)
	{
	case WM_SIZE:
		// 클라이언트 영역의 크기가 바뀐 뒤에 온다. 여기서는 적어 두기만 하고, 백 버퍼는 그리기 직전에 ( CEngine::Draw_Frame ) 맞춘다.
		m_bSizeChanged = true;
		return 0;

	case WM_PAINT:
		// 창을 드래그하는 동안에는 Windows 가 자기 루프를 돌아 Run이 멈춰 있다. 그동안에도 이 메시지는 오므로 여기서 한 장 그린다.
		m_pHandler->Draw_Frame();
		break;			// "다 그렸다"고 적는 일은 기본 처리에 맡긴다. ( 적지 않으면 WM_PAINT 가 끝없이 온다. )

	case WM_DPICHANGED:
	{
		// 배율이 다른 모니터로 옮겨 갔다. Windows 가 권하는 자리와 크기를 그대로 받는다.
		const RECT* pRect = reinterpret_cast<const RECT*>(lParam);

		SetWindowPos(hWnd, nullptr, pRect->left, pRect->top,
			pRect->right - pRect->left, pRect->bottom - pRect->top, SWP_NOZORDER | SWP_NOACTIVATE);
		return 0;
	}

	case WM_DESTROY:
		// 창이 없어졌다. 핸들을 비우고, 큐에 WM_QUIT을 넣어 루프가 끝나게 한다.
		m_hWnd = nullptr;
		PostQuitMessage(0);
		return 0;
	}

	// 직접 처리하지 않는 메시지는 기본 처리에 맡긴다. ( WM_CLOSE 의 기본 처리가 DestroyWindow 다. )
	return DefWindowProc(hWnd, iMessage, wParam, lParam);
}

CWindow* CWindow::Create(const ENGINE_DESC& EngineDesc, IWindow_Handler* pHandler)
{
	CWindow* pInstance = new CWindow();

	if (FAILED(pInstance->Initialize(EngineDesc, pHandler)))
	{
		MSG_BOX("Failed to Created : CWindow");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CWindow::Free()
{
	__super::Free();

	// 1. 창이 아직 살아 있으면 없앤다. ( 사용자가 닫았다면 WM_DESTROY 에서 이미 비웠다 )
	if (nullptr != m_hWnd)
		DestroyWindow(m_hWnd);

	// 2. 등록한 창 클래스를 지운다.
	UnregisterClass(g_pWindowClassName, m_hInstance);

	g_pWindow = nullptr;
}
