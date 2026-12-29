#pragma once

#include "Base.h"

// DirectX 는 이 헤더를 포함한 Engine 안의 파일에서만 보인다. ( 공개 헤더에는 넣지 않는다. )
#include <d3d11.h>
#include <dxgi1_2.h>
#include <wrl/client.h>

NS_BEGIN(Engine)

using Microsoft::WRL::ComPtr;

// 그래픽 장치. 장치 · 컨텍스트 · 스왑 체인 · 백 버퍼의 렌더 타깃 뷰를 든다.
// Engine 안에서만 쓴다. ( ENGINE_DLL 을 붙이지 않았고, 헤더도 Private에 둔다. )

class CGraphic_Device final : public CBase
{
private:
	CGraphic_Device()				= default;
	virtual ~CGraphic_Device()		= default;

public:
	HRESULT							Initialize(HWND hWnd);
	void							Clear_BackBuffer_View(const _float4& vClearColor);			// 백 버퍼를 다시 묶고 한 색으로 지운다.
	HRESULT							Present(_bool bVSync);										// 백 버퍼를 화면에 내보낸다.
	HRESULT							Resize_BackBuffer();										// 창의 지금 크기를 읽어, 백 버퍼와 다르면 다시 만든다. ( 0 이거나 같으면 건너뛴다. ) 
	ID3D11Device*					Get_Device() const { return m_pDevice.Get(); }				//  빌려 준다. 받은 쪽이 놓지 않는다.
	ID3D11DeviceContext*			Get_Context() const { return m_pContext.Get(); }

private:
	HRESULT							Ready_Device();
	HRESULT							Ready_SwapChain(HWND hWnd);
	HRESULT							Ready_BackBufferRenderTargetView();

private:
	// ComPtr 는 자기가 사라질 때 든 것의 Release 를 불러준다.
	// 놓는 순서는 Free() 가 손으로 정한다. ( 뷰 -> 스왑 체인 -> 컨텍스트 -> 장치 )
	ComPtr<ID3D11Device>			m_pDevice;													// 자원을 만든다.
	ComPtr<ID3D11DeviceContext>		m_pContext;													// 그리라고 명령한다. 
	ComPtr<IDXGISwapChain1>			m_pSwapChain;												// 백 버퍼를 들고, 화면에 내보낸다.
	ComPtr<ID3D11RenderTargetView>	m_pBackBufferRTV;											// 백 버퍼를 "그릴 곳"으로 쓰게 해 주는 뷰

public:
	static CGraphic_Device*			Create(HWND hWnd);

protected:
	virtual void					Free() override;
};

NS_END
