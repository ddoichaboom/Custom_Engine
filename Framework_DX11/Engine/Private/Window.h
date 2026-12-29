#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class IWindow_Handler;

// 창 하나를 만들고, 그 창에 온 메시지를 처리한다.
// Engine 안에서만 쓴다. ( 밖에서 부르는 곳이 없어 ENGINE_DLL 을 붙이지 않았고, 헤더도 Private 에 둔다 )
class CWindow final : public CBase
{
private:
	CWindow()					= default;
	virtual ~CWindow()			= default;

public:
	HRESULT						Initialize(const ENGINE_DESC& EngineDesc, IWindow_Handler* pHandler);
	_bool						Pump_Messages();									// 쌓인 메시지를 모두 처리한다. 끝내야 하면 false
	_int						Get_ExitCode() const { return m_iExitCode; }
	HWND						Get_hWnd() const { return m_hWnd; }					// 장치가 이 창에 그리려면 필요하다.
	_bool						Consume_SizeChanged();								// 지난번에 물은 뒤로 클라이언트 영역의 크기가 바뀌었는가. ( 물으면 표시를 지운다. ) 

private:
	// Windows 가 부르는 함수. this 가 없어 static 이다. 창 객체를 찾아 Handle_Message 로 넘긴다.
	static LRESULT CALLBACK		WndProc(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam);
	LRESULT						Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam);

private:
	HINSTANCE					m_hInstance	= { nullptr };
	HWND						m_hWnd		= { nullptr };
	_int						m_iExitCode	= {};									// WM_QUIT 에 실려 온 종료 코드
	_bool						m_bSizeChanged = { false };							// WM_SIZE 가 적어 두고, Consume_SizeChanged 가 지운다.
	IWindow_Handler*			m_pHandler = { nullptr };							// 창이 부탁할 곳. 빌려 쓰는 것이라 놓지 않는다.

public:
	static CWindow*				Create(const ENGINE_DESC& EngineDesc, IWindow_Handler* pHandler);

protected:
	virtual void				Free() override;
};

NS_END
