#pragma once

#include "Base.h"
#include "Window_Handler.h"

// 이름만 알린다. (d3d11.h 는 공개 헤더에 넣지 않는다.
struct ID3D11Device;
struct ID3D11DeviceContext;

NS_BEGIN(Engine)

// 엔진의 창구. 실행 파일은 이것을 만들고, 돌리고, 지운다.
// 창의 부탁은 IWindow_Handler 로 받는다. ( protected 상속이라 밖에서는 CEngine 을 IWindow_Handler 로 바꿔부를 수 없다. )
class ENGINE_DLL CEngine  : public CBase, protected IWindow_Handler
{
protected:
	CEngine()				= default;
	virtual ~CEngine()		= default;

public:
	HRESULT					Initialize(const ENGINE_DESC& EngineDesc);
	_int					Run();					// 창이 닫힐 때까지 돈다

protected:
	// 창이 메시지를 받으면 가장 먼저 부른다. 다 처리했으면 true. ( 자식이 채우는 자리. 엔진은 하는 일이 없다. )
	virtual _bool			Handle_Message(HWND hWnd, UINT iMessage, WPARAM wParam, LPARAM lParam) override { return false; }

	// 백 버퍼를 지운 뒤, 화면에 내보내기 전에 불린다. ( 자식이 채우는 자리. 엔진은 하는 일이 없다. )
	virtual void			Render() {}

	// 상속한 쪽에만 빌려준다. 참조를 늘리지 않으니 받은 쪽이 놓지 않는다.
	HWND					Get_hWnd() const;
	ID3D11Device*			Get_Device() const;
	ID3D11DeviceContext*	Get_Context() const;

	// 백 버퍼를 지우는 색. 바꾸면 다음 장부터 보인다. 
	const _float4&			Get_ClearColor() const { return m_vClearColor; }
	void					Set_ClearColor(const _float4& vColor) { m_vClearColor = vColor; }

	// 앞 장을 그리기 시작한 때부터 이번 장을 그리기 시작한 때까지의 초. 첫 장은 0 이다.
	_double					Get_FrameDelta() const { return m_dFrameDelta; }

	// 수직 동기화. 바꾸면 이번 장을 내보낼 때부터 쓴다.
	_bool					Get_VSync() const { return m_bVSync; }
	void					Set_VSync(_bool bVSync) { m_bVSync = bVSync; }

	// 1초에 그릴 장 수의 위쪽 끝. 0 이면 제한이 없다.
	_int					Get_MaxFPS() const { return m_iMaxFPS; }
	void					Set_MaxFPS(_int iMaxFPS) { m_iMaxFPS = iMaxFPS; }
private:
	// 화면 한 장을 그려 내보낸다. Run 이 한 바퀴에 한 번, 그리고 창이 WM_PAINT 를 받을 때 부른다. ( final : 자식은 Render 만 채운다. )
	virtual void			Draw_Frame() override final;

private:
	class CWindow*			m_pWindow				= { nullptr };
	class CGraphic_Device*	m_pGraphic_Device		= { nullptr };
	class CTimer*			m_pTimer				= { nullptr };				// 앞 장과의 간격을 재는 시계
	class CTriangle*		m_pTriangle				= { nullptr };
	_float4					m_vClearColor			= { 0.f, 0.f, 1.f, 1.f };	// 백 버퍼를 지우는 색.  처음은 파란색
	_double					m_dFrameDelta			= {};						// 이번 장에 잰 간격 ( 초 ). 첫 장은 0.
	_bool					m_bVSync				= { true };					// 모니터의 주사에 맞춰 내보내는가.
	_int					m_iMaxFPS				= {};						// 1초에 그릴 장 수의 위쪽 끝. 0이면 제한이 없다.
	_bool					m_bCanDraw				= { false };				// 지금 그려도 되는가. Run이 켜고, 그리는 동안 꺼지고, 끝까지 그려야 다시 켜진다.
	HRESULT					m_hrDraw				= { S_OK };					// 그리다 실패했을 때의 번호

public:
	static CEngine*			Create(const ENGINE_DESC& EngineDesc);

protected:
	virtual void			Free() override;
};

NS_END
