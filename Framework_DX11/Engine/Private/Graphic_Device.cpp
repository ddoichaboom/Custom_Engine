#include "Graphic_Device.h"

HRESULT CGraphic_Device::Initialize(HWND hWnd)
{
	// 1. 장치와 컨텍스트를 만든다.
	if (FAILED(Ready_Device()))
		return E_FAIL;
	
	// 2. 스왑 체인을 만든다. ( 백 버퍼가 여기서 생긴다. )
	if (FAILED(Ready_SwapChain(hWnd)))
		return E_FAIL;

	// 3. 백 버퍼에 그릴 수 있게 렌더 타깃 뷰를 만든다.
	if (FAILED(Ready_BackBufferRenderTargetView()))
		return E_FAIL;

	return S_OK;
}

void CGraphic_Device::Clear_BackBuffer_View(const _float4& vClearColor)
{
	// 1. 백 버퍼를 그릴 곳으로 묶는다. 
	// 지우기만 할 때는 묶지 않아도 된다. 묶는 것은 이 위에 그릴 것 ( 곧 붙일 ImGui )을 위해서다. 플립 방식은 내보낼 때마다 묶인 것이 풀리므로 프레임마다 다시 묶는다.
	// 이미 든 것을 넘기는 자리라 GetAddressOf() 다. ( &를 쓰면 든 것을 놓아 버린다. )
	m_pContext->OMSetRenderTargets(1, m_pBackBufferRTV.GetAddressOf(), nullptr);

	// 2. 한 색으로 지운다. ( R, G, B, A 순서의 실수 넷 )
	m_pContext->ClearRenderTargetView(m_pBackBufferRTV.Get(), &vClearColor.x);
}

HRESULT CGraphic_Device::Present(_bool bVSync)
{
	// ( 수직 동기화 )  
	// 첫 인자 1 : 모니터가 화면을 새로 그릴 때에 맞춰 내보낸다. / 0 : 기다리지 않고 내보낸다.
	return m_pSwapChain->Present(true == bVSync ? 1 : 0, 0);
}

HRESULT CGraphic_Device::Resize_BackBuffer()
{
	// 1. 창의 지금 클라이언트 영역 크기를 읽는다. ( 창의 핸들은 스왑 체인에게 묻는다. )
	//		크기를 읽는 곳은 여기 한 곳이다. 아래의 두 검사와 ResizeBuffers 가 같은 숫자를 쓴다.
	HWND hWnd = { nullptr };
	if (FAILED(m_pSwapChain->GetHwnd(&hWnd)))
		return E_FAIL;

	RECT rcClient{};

	if (FALSE == GetClientRect(hWnd, &rcClient))
		return E_FAIL;

	// 클라이언트 영역은 왼쪽 위가 ( 0, 0 ) 이라 오른쪽 · 아래가 곧 폭 · 높이다.
	const _uint iWidth = (_uint)rcClient.right;
	const _uint iHeight = (_uint)rcClient.bottom;

	// 2. 폭이나 높이가 0 이면 건너뛴다. ( 최소화했거나 높이를 끝까지 줄였다. )
	if (0 == iWidth || 0 == iHeight)
		return S_OK;

	// 3. 지금 백 버퍼와 크기가 같으면 건너뛴다. ( 최소화를 되돌렸을 때처럼 )
	DXGI_SWAP_CHAIN_DESC1 SwapChainDesc{};

	if (FAILED(m_pSwapChain->GetDesc1(&SwapChainDesc)))
		return E_FAIL;

	if (iWidth == SwapChainDesc.Width && iHeight == SwapChainDesc.Height)
		return S_OK;

	// 4. 백 버퍼를 붙든 뷰를 놓는다. ( 놓지 않으면 ResizeBuffers가 실패한다. )
	//		묶인 것을 푸는 줄은 문서가 ResizeBuffers 앞에 요구하는 조건이다. ( 이 노트북의 런타임은 스스로 풀어 주지만 문서의 약속은 아니다. )
	m_pContext->OMSetRenderTargets(0, nullptr, nullptr);
	m_pBackBufferRTV.Reset();

	// 5. 백 버퍼를 다시 만든다.
	// 버퍼 수 0 : 그대로.  너비 · 높이 : 위에서 읽은 크기.        포맷 UNKNOWN : 그대로.       플래그 0 : 만들 때 준 플래그와 같아야 한다.
	const HRESULT hr = m_pSwapChain->ResizeBuffers(0, iWidth, iHeight, DXGI_FORMAT_UNKNOWN, 0);
	if (FAILED(hr))
		return hr;

	// 6. 새 백 버퍼로 뷰를 다시 만든다.
	return Ready_BackBufferRenderTargetView();
}

HRESULT CGraphic_Device::Ready_Device()
{
	_uint iFlags = {};

#ifdef _DEBUG
	// 디버그 레이어를 켠다. 틀린 호출과 놓지 않은 객체를 출력 창에 글로 알려 준다.
	iFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	// 만들어 받는 자리라 ReleaseAndGetAddressOf() 다.
	// 어댑터 nullptr : 기본 그래픽 카드.			 기능 수준 nullptr : 11.0 아래로 내려가며 시도한다.
	if (FAILED(D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, iFlags, nullptr, 0, D3D11_SDK_VERSION,
		m_pDevice.ReleaseAndGetAddressOf(), nullptr, m_pContext.ReleaseAndGetAddressOf())))
		return E_FAIL;

	return S_OK;
}

HRESULT CGraphic_Device::Ready_SwapChain(HWND hWnd)
{
	// 1. 스왑 체인은 팩토리가 만든다. 팩토리를 새로 만들지 않고, 이 장치를 만든 팩토리를 거슬러 올라가 얻는다. ( 장치 -> 어댑터 -> 팩토리 )
	// 셋 다 이 함수 안에서만 쓰는 ComPtr 라, 어느 줄에서 나가든 알아서 놓인다.
	ComPtr<IDXGIDevice>			pDXGIDevice;
	ComPtr<IDXGIAdapter>		pAdapter;
	ComPtr<IDXGIFactory2>		pFactory;

	if (FAILED(m_pDevice->QueryInterface(IID_PPV_ARGS(pDXGIDevice.ReleaseAndGetAddressOf()))))
		return E_FAIL;

	if (FAILED(pDXGIDevice->GetAdapter(pAdapter.ReleaseAndGetAddressOf())))
		return E_FAIL;

	if (FAILED(pAdapter->GetParent(IID_PPV_ARGS(pFactory.ReleaseAndGetAddressOf()))))
		return E_FAIL;

	// 2. 스왑 체인의 설정을 채운다.
	DXGI_SWAP_CHAIN_DESC1 SwapChainDesc{};
	SwapChainDesc.Width					= 0;									// 0 이면 창의 클라이언트 영역 크기를 쓴다.
	SwapChainDesc.Height				= 0;
	SwapChainDesc.Format				= DXGI_FORMAT_R8G8B8A8_UNORM;			// 한 점에 R · G · B · A 를 8비트씩
	SwapChainDesc.SampleDesc.Count		= 1;									// 플립 방식은 백 버퍼에 멀티 샘플링을 쓸 수 없다.
	SwapChainDesc.BufferUsage			= DXGI_USAGE_RENDER_TARGET_OUTPUT;		// 그림을 그려 넣는 용도
	SwapChainDesc.Scaling				= DXGI_SCALING_NONE;					// 창과 백 버퍼의 크기가 잠깐 다를 때 그림을 늘리지 않는다.
	SwapChainDesc.BufferCount			= 2;									// 플립 방식은 2 이상이어야 한다.
	SwapChainDesc.SwapEffect			= DXGI_SWAP_EFFECT_FLIP_DISCARD;		// 플립 방식. 내보낸 버퍼의 내용은 남기지 않는다.

	// 3. 스왑 체인을 만든다. 
	if (FAILED(pFactory->CreateSwapChainForHwnd(m_pDevice.Get(), hWnd, &SwapChainDesc, 
												nullptr, nullptr,				//(뒤의 nullptr 둘 : 전체 화면 설정 없음, 특정 모니터로 묶지 않음)
												m_pSwapChain.ReleaseAndGetAddressOf())))
		return E_FAIL;

	return S_OK;
}

HRESULT CGraphic_Device::Ready_BackBufferRenderTargetView()
{
	// 1. 스왑 체인이 든 백 버퍼( 텍스처 )를 꺼낸다.
	ComPtr<ID3D11Texture2D> pBackBuffer;

	if (FAILED(m_pSwapChain->GetBuffer(0, IID_PPV_ARGS(pBackBuffer.ReleaseAndGetAddressOf()))))
		return E_FAIL;
	
	// 2. 그 텍스처를 "그릴 곳"으로 쓰게 해 주는 뷰를 만든다. ( 설정 nullptr : 텍스처의 포맷 그대로 )
	if (FAILED(m_pDevice->CreateRenderTargetView(pBackBuffer.Get(), nullptr, m_pBackBufferRTV.ReleaseAndGetAddressOf())))
		return E_FAIL;

	D3D11_TEXTURE2D_DESC BackBufferDesc{};
	pBackBuffer->GetDesc(&BackBufferDesc);

	const D3D11_VIEWPORT Viewport = { 0.f, 0.f, (_float)BackBufferDesc.Width, (_float)BackBufferDesc.Height, 0.f, 1.f };
	m_pContext->RSSetViewports(1, &Viewport);

	return S_OK;
}

CGraphic_Device* CGraphic_Device::Create(HWND hWnd)
{
	CGraphic_Device* pInstance = new CGraphic_Device();

	if (FAILED(pInstance->Initialize(hWnd)))
	{
		MSG_BOX("Failed to Created : CGraphic_Device");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CGraphic_Device::Free()
{
	__super::Free();

	// 만든 순서의 반대로 손으로 놓는다. ( 뷰 -> 스왑 체인 -> 컨텍스트, 장치가 맨 마지막 )
	// 1. 백 버퍼의 뷰를 놓는다. 
	m_pBackBufferRTV.Reset();

	// 2. 스왑 체인을 놓는다. 
	m_pSwapChain.Reset();

#pragma region 나중에 다시 사용
	// 3. 놓은 것이 지금 실제로 없어지게 한다.
	// DirectX는 놓은 객체를 바로 없애지 않고 미뤄 둔다. 묶인 것을 풀고 ( ClearState ) 밀린 명령을 내보내면 ( Flush ) 그 자리에서 없앤다.
	//if (nullptr != m_pContext)
	//{
	//	m_pContext->ClearState();
	//	m_pContext->Flush();
	//}
#pragma endregion

	// 3. 컨텍스트를 놓는다. ( 든 채로 아래의 보고를 부르면 컨텍스트가 남은 객체로 찍힌다. )
	m_pContext.Reset();

#ifdef _DEBUG
	// 4. 장치가 아직 살아 있는 이 자리에서, 놓지 않은 객체가 남았는지 종류 이름과 함께 출력 창에 알려준다.
	// IGNORE_INTERNAL : 밖에서 붙든 수( RefCnt )가 0 인 객체는 찍지 않는다. 그래서 정상이면 장치 한 줄만 찍힌다.
	// ( DirectX 는 놓은 객체를 바로 없애지 않고 미뤄둔다. 그런 객체도 밖에서 붙든 수가 0이라 여기서 걸러진다. )
	ComPtr<ID3D11Debug> pDebug;

	if (nullptr != m_pDevice &&
		SUCCEEDED(m_pDevice->QueryInterface(IID_PPV_ARGS(pDebug.ReleaseAndGetAddressOf()))))
		pDebug->ReportLiveDeviceObjects(D3D11_RLDO_DETAIL | D3D11_RLDO_IGNORE_INTERNAL); 

	// 보고에 쓴 창구도 장치를 붙들고 있다. 먼저 놓아야 아래에서 장치가 실제로 없어진다.
	pDebug.Reset();
#endif

	// 5. 장치를 맨 마지막에 놓는다.
	m_pDevice.Reset();
}
