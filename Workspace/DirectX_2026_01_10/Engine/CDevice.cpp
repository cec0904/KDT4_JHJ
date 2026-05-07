#include "pch.h"
#include "CDevice.h"
#include <Engine/CGameEngineStringConvert.h>

USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CDevice)

HRESULT CDevice::AdaptrSetting()
{
    //HRESULT hr = CreateDXGIFactory1(__uuidof(IDXGIFactory1), (void**)&m_Factory);

    HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(&m_Factory));

    if (FAILED(hr))
    {
        return E_FAIL;
    }

    DXGI_ADAPTER_DESC1 Desc;
	SIZE_T MaxDedicatedVideoMemory = 0;

    for (UINT i = 0; ; ++i)
    {
        ComPtr<IDXGIAdapter1> pAdapter;
        
        HRESULT hr = m_Factory->EnumAdapters1(i, pAdapter.GetAddressOf());

        if (hr == DXGI_ERROR_NOT_FOUND)
        {
            break; // 더 이상 어댑터가 없음
        }

       
        pAdapter->GetDesc1(&Desc);

        if (nullptr == pAdapter)
        {
            return E_FAIL;
        }

      
        // WARP(소프트웨어 렌더링) 어댑터는 제외
        if (Desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
        {
            continue;
        }

        // VRAM 용량을 기준으로 최고의 어댑터 선택
        if (Desc.DedicatedVideoMemory > MaxDedicatedVideoMemory)
        {
            MaxDedicatedVideoMemory = Desc.DedicatedVideoMemory;
            m_BestAdapter = pAdapter; // 최적의 어댑터 포인터 저장;
        }
    }

#if defined(_DEBUG)
    // 그래픽 카드 정보 출력
    {
        {
            // 최신 어뎁터의 정보를 DXGI_ADAPTER_DESC1 구조체에 받아온다.
            m_BestAdapter->GetDesc1(&Desc);

            GraphicInfomation GraphicDesc = {};
            GraphicDesc.m_GraphicName = CGameEngineStringConvert::ConsoleWStringToString(Desc.Description);

            // 1. size_t 자료형 정수 바이트 단위로 나옴.여기에다가 GigaByte로 바꾸려면 / 1024 * 1024 * 1024를 해줘야함.
            // 2. 7.77777... 나오니까 std::round로 반올림
            // 3. %.2f로 소수점 2자리까지 출력
            DOUBLE m_GraphicMemory = (Desc.DedicatedVideoMemory / ONE_GB);
            GraphicDesc.m_GraphicVideoMemory = std::round(m_GraphicMemory);

            printf_s("Graphic adapter Infomation : %s\n", GraphicDesc.m_GraphicName.c_str());
            //std::cout << "Graphic Memory Infomation : " << std::round(m_GraphicMemory) << std::endl;
            printf_s("Graphic Memory Infomation : %.2f GB\n", GraphicDesc.m_GraphicVideoMemory);
          
        } 
    }
#endif

	return S_OK;
}

HRESULT CDevice::Initialize(HWND _hWnd, HINSTANCE _hInstance, BOOL _isWindowed, LONG _lnWinSizeX, LONG _lnWinSizeY)
{
    if (FAILED(CDevice::AdaptrSetting()))
    {
        return E_FAIL;
    }

    {
        m_DeviceDesc.m_hWnd = _hWnd;
        m_DeviceDesc.m_hInst = _hInstance;

        m_DeviceDesc.m_WindowMode = _isWindowed;
        m_DeviceDesc.m_iWinSizeX = _lnWinSizeX;
        m_DeviceDesc.m_iWinSizeY = _lnWinSizeY;

        mRS.Width = _lnWinSizeX;
        mRS.Height = _lnWinSizeY;
    }

#if defined(_DEBUG)
    UINT Flag = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
    Flag |= D3D11_CREATE_DEVICE_DEBUG;
#else
    UINT Flag = D3D11_CREATE_DEVICE_BGRA_SUPPORT;
#endif // _DEBUG

    D3D_FEATURE_LEVEL LevelResult = {};

    std::vector<D3D_FEATURE_LEVEL> FeatureLevels =
    {
        D3D_FEATURE_LEVEL_11_1, // DX 11.1
        D3D_FEATURE_LEVEL_11_0, // DX 11.0
        D3D_FEATURE_LEVEL_10_1, // DX 10.1
        D3D_FEATURE_LEVEL_10_0, // DX 10.0
        D3D_FEATURE_LEVEL_9_3,  // DX 9.3 (선택적)
        D3D_FEATURE_LEVEL_9_2,
        D3D_FEATURE_LEVEL_9_1
    };

 

    UINT NumFeatureLevels = (UINT)FeatureLevels.size();

    if (FAILED(D3D11CreateDevice(
        m_BestAdapter.Get(), 
        D3D_DRIVER_TYPE_UNKNOWN, 
        0, 
        Flag, FeatureLevels.data(), 
        NumFeatureLevels, 
        D3D11_SDK_VERSION, 
        m_Device.GetAddressOf(), 
        &LevelResult, 
        m_Context.GetAddressOf())))
    {
        return E_FAIL;
    }

#pragma region MSAA 확인 (굳이 필요 없을 듯)
     UINT SampleCount = 4;
     UINT NumQualityLevels = 0;
     
     HRESULT hr = m_Device->CheckMultisampleQualityLevels(DXGI_FORMAT_R8G8B8A8_UNORM, SampleCount, &NumQualityLevels);
     
     if (FAILED(hr) || NumQualityLevels < 1)
     {
         // MSAA 비활성화
         SampleCount = 1;
     }
#pragma endregion

  

    DXGI_SWAP_CHAIN_DESC SwapDesc;
    ZeroMemory(&SwapDesc, sizeof(DXGI_SWAP_CHAIN_DESC));

    SwapDesc.BufferDesc.Width = _lnWinSizeX;

    SwapDesc.BufferDesc.Height = _lnWinSizeY;

    SwapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    //SwapDesc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    // 화면 주사율
    SwapDesc.BufferDesc.RefreshRate.Numerator = 1;
    SwapDesc.BufferDesc.RefreshRate.Denominator = 60;

    // 스케일링
    // 화면 출력 시 스케일링을 시스템이나 그래픽 카드에게 맡김.
    SwapDesc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    SwapDesc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;

    // 백버퍼의 수를 지정한다.
    SwapDesc.BufferCount = 1;

    // 버퍼의 용도 : 버퍼를 화면 출력용으로 사용하겠다.
    SwapDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;

    SwapDesc.OutputWindow = _hWnd;

    SwapDesc.SampleDesc.Count = SampleCount;
    SwapDesc.SampleDesc.Quality = 0;
    SwapDesc.Windowed = _isWindowed;

    // SwapChain 이 버퍼를 전환할 때 사용하는 동작을 지정한다. 
    //DXGI_SWAP_EFFECT_DISCARD : 버퍼의 이전 내용을 무시하고 전환한다. 
    SwapDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    /////////////////////////////// SwapChain 버퍼를 정보를 채웠다. ////////////////////////////////

   /* IDXGIDevice* pDevice = nullptr;
    m_pDevice->QueryInterface(__uuidof(IDXGIDevice), (void**)&pDevice);

    IDXGIAdapter* pAdapter = nullptr;
    pDevice->GetParent(__uuidof(IDXGIAdapter), (void**)&pAdapter);

    IDXGIFactory* pFactory = nullptr;
    pAdapter->GetParent(__uuidof(IDXGIFactory), (void**)&pFactory);*/

    ComPtr<IDXGIDevice> pDXGIDevice;
    m_Device->QueryInterface(IID_PPV_ARGS(&pDXGIDevice));

    ComPtr<IDXGIAdapter> pDXGIAdapter;
    pDXGIDevice->GetParent(IID_PPV_ARGS(&pDXGIAdapter));

    ComPtr<IDXGIFactory> pDXGIFactory;
    pDXGIAdapter->GetParent(IID_PPV_ARGS(&pDXGIFactory));


    if (FAILED(pDXGIFactory->CreateSwapChain(m_Device.Get(), &SwapDesc, m_SwapChain.GetAddressOf())))
    {
        ERR_MSG_BOX("스왑체인 만들기에 실패했습니다.");

        return E_FAIL;
    }

    // 도화지를 만들어야 한다.("백버퍼")
    ComPtr<ID3D11Texture2D> BackBuffer;

    if (FAILED(m_SwapChain->GetBuffer(0, IID_PPV_ARGS(&BackBuffer))))
    {
        ERR_MSG_BOX("BackBuffer 만들기 실패했습니다.");

        return E_FAIL;
    }

    if (FAILED(m_Device->CreateRenderTargetView(BackBuffer.Get(), nullptr, m_TargetView.GetAddressOf())))
    {
        ERR_MSG_BOX("렌더 타겟 뷰 생성에 실패했습니다.");

        return E_FAIL;
    }

    D3D11_TEXTURE2D_DESC Depth_Desc;
    ZeroMemory(&Depth_Desc, sizeof(D3D11_TEXTURE2D_DESC));

    Depth_Desc.Width = _lnWinSizeX;
    Depth_Desc.Height = _lnWinSizeY;
    Depth_Desc.ArraySize = 1;

    Depth_Desc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    Depth_Desc.Usage = D3D11_USAGE_DEFAULT;
    Depth_Desc.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    Depth_Desc.SampleDesc.Quality = 0;
    Depth_Desc.SampleDesc.Count = SampleCount;
    Depth_Desc.MipLevels = 1;

    ComPtr<ID3D11Texture2D> pDepthStencilTexture;

    if (FAILED(m_Device->CreateTexture2D(&Depth_Desc, nullptr, pDepthStencilTexture.GetAddressOf())))
    {
        ERR_MSG_BOX("pDepthStencilTexture 생성에 실패했습니다.");

        return E_FAIL;
    }

    if (FAILED(m_Device->CreateDepthStencilView(pDepthStencilTexture.Get(), nullptr, m_DeathStencilView.GetAddressOf())))
    {
        ERR_MSG_BOX("CreateDepthStencilView 만들기에 실패했습니다.");

        return E_FAIL;
    }

    // 뷰포트
    D3D11_VIEWPORT VP = {};
    ZeroMemory(&VP, sizeof(D3D11_VIEWPORT));

    VP.Width =  static_cast<FLOAT>(_lnWinSizeX);
    VP.Height = static_cast<FLOAT>(_lnWinSizeY);

    VP.MaxDepth = 1.0f;
    
    m_Context->RSSetViewports(1, &VP);

    //////////////////////////////////////////
    /// Font 출력을 위한 2D 초기화
    ///

    // D2D1_FACTORY_TYPE_SINGLE_THREADED	: 싱글 스레드 환경 
    // D2D1_FACTORY_TYPE_MULTI_THREADED		: 멀티스레드 환경 
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &m2DFactory)))
    {
        return false;
    }

    // 픽셀을 저장하는 모든 객체는 Surface라는것을 들고있다.
    // D3D 랜더타겟이랑 D2D 랜더타겟을 연견 해줘야한다. 
    IDXGISurface* BackSurface = nullptr;

    // D3D Surface를 얻어온다.
    m_SwapChain->GetBuffer(0, IID_PPV_ARGS(&BackSurface));

    // D2D 용 랜더타겟을 만들어주자.
    //1. D2D 랜더타겟 프로퍼티 지정
    // GPU를 사용하고,RGB 포멧은 기본, 알파는 더해준다. 
    D2D1_RENDER_TARGET_PROPERTIES prop =
        D2D1::RenderTargetProperties(
            D2D1_RENDER_TARGET_TYPE_HARDWARE,
            D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED));


    if (FAILED(m2DFactory->CreateDxgiSurfaceRenderTarget(BackSurface, prop, &m2DTarget)))
    {
        SAFE_RELEASE(BackSurface);
        return false;
    }

    SAFE_RELEASE(BackSurface);


    OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
    OutputDebugStringW(L"                                                                    D3D11 Device Initialize() Sucess! \r ");
    OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");


	return S_OK;
}


FVector2D CDevice::GetResolutionRatio() const
{
	// 윈도우 클라이언트 영역의 크기를 얻어올것이다
	RECT WindowRC;
	// 클라이언트 좌표의 크기 
	::GetClientRect(m_DeviceDesc.m_hWnd, &WindowRC);

	//클라이언트 창의 크기
	float Width = static_cast<float>(WindowRC.right - WindowRC.left);
	float Height = static_cast<float>(WindowRC.bottom - WindowRC.top);

	//비율 : 현재 게임 해상도 / 기본 클라이언트 영역의 길이
	return FVector2D(mRS.Width / Width, mRS.Height / Height);
}


void CDevice::ClearBackBuffer(_float4 ClearColor)
{
    m_Context->ClearRenderTargetView(m_TargetView.Get(), (const FLOAT*)&ClearColor);
}

void CDevice::ClearDepthStencill(FLOAT Depth, UCHAR Stencill)
{
    m_Context->ClearDepthStencilView(m_DeathStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, Depth, Stencill);
}

void CDevice::SetTarget()
{
    m_Context->OMSetRenderTargets(1, m_TargetView.GetAddressOf(), m_DeathStencilView.Get());
}

void CDevice::Render(float DeltaTime)
{
    // 렌더링 준비가 완료되는 대로 바로 즉시 출력한다.
    m_SwapChain->Present(0, 0);
}

CDevice::CDevice()
{
	
}

CDevice::~CDevice()
{
    //폰트 해제
    SAFE_RELEASE(m2DFactory);
    SAFE_RELEASE(m2DTarget)
}
