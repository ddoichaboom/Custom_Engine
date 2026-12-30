#include "Triangle.h"

#include <d3dcompiler.h>

// 이 파일에서만 쓰는 것
namespace
{
	const _tchar* const SHADER_PATH = TEXT("../../Engine/ShaderFiles/Shader_Triangle.hlsl");

	struct VTXCOLOR
	{
		_float3 vPosition;
		_float4 vColor;
	};

	HRESULT Compile_Shader(const _char* pEntryPoint, const _char* pTarget, ComPtr<ID3DBlob>& pCode)
	{
		_uint iFlags = D3DCOMPILE_ENABLE_STRICTNESS;

#ifdef _DEBUG
		iFlags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

		ComPtr<ID3DBlob> pError;

		const HRESULT hr = D3DCompileFromFile(SHADER_PATH, nullptr, nullptr, pEntryPoint, pTarget, iFlags, 0,
												pCode.ReleaseAndGetAddressOf(), pError.ReleaseAndGetAddressOf());

		// HLSL 을 잘못 썼으면 파일 이름과 줄 번호가 든 글이 온다. ( 파일을 못 찾았으면 글 없이 번호만 온다. )
		if (nullptr != pError)
			OutputDebugStringA((const _char*)pError->GetBufferPointer());

		return hr;
	}
}

HRESULT CTriangle::Initialize(ID3D11Device* pDevice)
{
	if (FAILED(Ready_Shaders(pDevice)))
		return E_FAIL;

	return Ready_VertexBuffer(pDevice);
}

void CTriangle::Render(ID3D11DeviceContext* pContext)
{
	const _uint iStride = sizeof(VTXCOLOR);
	const _uint iOffset = 0;

	pContext->IASetVertexBuffers(0, 1, m_pVertexBuffer.GetAddressOf(), &iStride, &iOffset);
	pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	pContext->IASetInputLayout(m_pInputLayout.Get());
	pContext->VSSetShader(m_pVertexShader.Get(), nullptr, 0);
	pContext->PSSetShader(m_pPixelShader.Get(), nullptr, 0);

	pContext->Draw(3, 0);
}

HRESULT CTriangle::Ready_Shaders(ID3D11Device* pDevice)
{
	ComPtr<ID3DBlob> pVSCode;
	ComPtr<ID3DBlob> pPSCode;

	if (FAILED(Compile_Shader("VS_MAIN", "vs_5_0", pVSCode)))
		return E_FAIL;

	if (FAILED(Compile_Shader("PS_MAIN", "ps_5_0", pPSCode)))
		return E_FAIL;

	if (FAILED(pDevice->CreateVertexShader(pVSCode->GetBufferPointer(), pVSCode->GetBufferSize(), nullptr, m_pVertexShader.ReleaseAndGetAddressOf())))
		return E_FAIL;

	if (FAILED(pDevice->CreatePixelShader(pPSCode->GetBufferPointer(), pPSCode->GetBufferSize(), nullptr, m_pPixelShader.ReleaseAndGetAddressOf())))
		return E_FAIL;

	const D3D11_INPUT_ELEMENT_DESC Elements[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, offsetof(VTXCOLOR, vPosition), D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, offsetof(VTXCOLOR, vColor), D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

	return pDevice->CreateInputLayout(Elements, _countof(Elements), pVSCode->GetBufferPointer(), pVSCode->GetBufferSize(), m_pInputLayout.ReleaseAndGetAddressOf());
}

HRESULT CTriangle::Ready_VertexBuffer(ID3D11Device* pDevice)
{
	const VTXCOLOR Vertices[] =
	{
		{ { 0.f, 0.5f, 0.f }, { 1.f, 0.f, 0.f, 1.f } },
		{ { 0.5f, -0.5f, 0.f }, { 0.f, 1.f, 0.f, 1.f } },
		{ { -0.5f, -0.5f, 0.f }, { 1.f, 1.f, 0.f, 1.f } },
	};

	D3D11_BUFFER_DESC BufferDesc{};
	BufferDesc.ByteWidth		= sizeof(Vertices);
	BufferDesc.Usage			= D3D11_USAGE_IMMUTABLE;
	BufferDesc.BindFlags		= D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA InitialData{};
	InitialData.pSysMem = Vertices;

	return pDevice->CreateBuffer(&BufferDesc, &InitialData, m_pVertexBuffer.ReleaseAndGetAddressOf());
}

CTriangle* CTriangle::Create(ID3D11Device* pDevice)
{
	CTriangle* pInstance = new CTriangle();

	if (FAILED(pInstance->Initialize(pDevice)))
	{
		MSG_BOX("Failed to Created : CTriangle");
		Safe_Release(pInstance);
	}
	return pInstance;
}

void CTriangle::Free()
{
	__super::Free();

	m_pVertexBuffer.Reset();
	m_pInputLayout.Reset();
	m_pPixelShader.Reset();
	m_pVertexShader.Reset();
}
