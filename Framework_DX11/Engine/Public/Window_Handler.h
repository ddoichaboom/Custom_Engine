#pragma once

#include "Engine_Defines.h"

NS_BEGIN(Engine)

// 창이 부탁하는 일의 목록. 창은 엔진 대신 이것만 안다.
class ENGINE_DLL IWindow_Handler
{
protected:
	~IWindow_Handler()	= default;			// 이 포인터로는 delete 할 수 없다. ( 창은 부탁만 하고 주인이 아니다. )

public:
	// 창이 메시지를 받으면 가장 먼저 부른다. 다 처리했으면 true
	virtual _bool		Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) = 0;

	// 창이 WM_PAINT 를 받으면 부른다. 화면 한 장을 그려 내보낸다.
	virtual void		Draw_Frame() = 0;
};

NS_END
