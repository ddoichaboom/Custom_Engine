#pragma once

#include "Graphic_Device.h"

NS_BEGIN(Engine)

// 삼각형 하나. 그리는 데 필요한 넷 ( 셰이더 둘 · 입력 레이아웃 · 정점 버퍼 )을 든다. Engine 안에서만 쓴다.
class CTriangle final : public CBase
{
private:
	CTriangle()					= default;
	virtual ~CTriangle()		= default;

public:
	HRESULT						Initialize(ID3D11Device* pDevice);
	void						Render(ID3D11DeviceContext* pContext);

private:
	HRESULT						Ready_Shaders(ID3D11Device* pDevice);
	HRESULT						Ready_VertexBuffer(ID3D11Device* pDevice);

private:
	ComPtr<ID3D11VertexShader>  m_pVertexShader;
	ComPtr<ID3D11PixelShader>   m_pPixelShader;
	ComPtr<ID3D11InputLayout>   m_pInputLayout;
	ComPtr<ID3D11Buffer>		m_pVertexBuffer;

public:
	static CTriangle*			Create(ID3D11Device* pDevice);

protected:
	virtual void				Free() override;
};

NS_END
