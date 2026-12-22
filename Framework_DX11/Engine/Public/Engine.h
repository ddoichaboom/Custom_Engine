#pragma once

#include "Base.h"

// 이름만 알린다. (d3d11.h 는 공개 헤더에 넣지 않는다.
struct ID3D11Device;
struct ID3D11DeviceContext;

NS_BEGIN(Engine)

// 엔진의 창구. 실행 파일은 이것을 만들고, 돌리고, 지운다.
class ENGINE_DLL CEngine  : public CBase
{
	friend class CWindow;		// 창만 Handle_Message 를 부를 수 있게 한다. ( public으로 열지 않으려고 )

protected:
	CEngine()				= default;
	virtual ~CEngine()		= default;

public:
	HRESULT					Initialize(const ENGINE_DESC& EngineDesc);
	_int					Run();					// 창이 닫힐 때까지 돈다

protected:
	// 창이 메시지를 받으면 가장 먼저 부른다. 다 처리했으면 true. ( 자식이 채우는 자리. 엔진은 하는 일이 없다. )
	virtual _bool			Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) { return false; }

	// 백 버퍼를 지운 뒤, 화면에 내보내기 전에 불린다. ( 자식이 채우는 자리. 엔진은 하는 일이 없다. )
	virtual void			Render() {}

	// 상속한 쪽에만 빌려준다. 참조를 늘리지 않으니 받은 쪽이 놓지 않는다.
	HWND					Get_hWnd() const;
	ID3D11Device*			Get_Device() const;
	ID3D11DeviceContext*	Get_Context() const;

private:
	class CWindow*			m_pWindow				= { nullptr };
	class CGraphic_Device*	m_pGraphic_Device		= { nullptr };

public:
	static CEngine*			Create(const ENGINE_DESC& EngineDesc);
	virtual void			Free() override;
};

NS_END
