#pragma once
#include <Engine/Engine_Defines.h>


BEGIN(Engine)
class CDevice final
{
private:
	struct FDeviceDesc
	{
		HINSTANCE m_hInst = 0;
		HWND m_hWnd = 0;

		LONG m_iWinSizeX = 0;
		LONG m_iWinSizeY = 0;
		BOOL m_WindowMode = FALSE;
	}; 

	// 구조체 인스턴스 생성 (필수!)
	FDeviceDesc m_DeviceDesc;

	//해상도 
	//이 해상도는 CreateWindow 에서 사용한 윈도우 크기가 아닌, 실제 클라이언트 영역의 해상도이다.
	// 윈도우의 클라이언트 영역이랑은 해상도가 다를수 있다. 
	FResolution mRS;

	// Device : DX가 기능을 모두 이 디바이스를 통해서 가져온다.
	ComPtr<ID3D11Device> m_Device;

	// context
	ComPtr<ID3D11DeviceContext> m_Context;

	// Device SwapChain
	ComPtr<IDXGISwapChain> m_SwapChain;

	// 팩토리 객체
	ComPtr<IDXGIFactory1> m_Factory;

	// 제일 좋은 그래픽 카드
	ComPtr<IDXGIAdapter1> m_BestAdapter;

	// 화면에 그려질 녀석이다.
	ComPtr<ID3D11RenderTargetView> m_TargetView;

	ComPtr<ID3D11DepthStencilView> m_DeathStencilView;

	//폰트
	//폰트용 2D 랜더타겟
	ID2D1RenderTarget* m2DTarget = nullptr;
	//2D 관련 객체를 생성하기 위한 진입점
	ID2D1Factory* m2DFactory = nullptr;

public:
	ID2D1RenderTarget* Get2DTarget() const
	{
		return m2DTarget;
	}

	DECLARE_SINGLETON(CDevice)

public:
	HRESULT AdaptrSetting();
	HRESULT Initialize(HWND _hWnd, HINSTANCE _hInstance, BOOL _isWindowed, LONG _lnWinSizeX, LONG _lnWinSizeY);

	ID3D11Device* Get_Device() const
	{
		return m_Device.Get();
	}

	ID3D11DeviceContext* Get_Context() const
	{
		return m_Context.Get();
	}

	const FDeviceDesc* Get_DeviceDesc() const 
	{ 
		return &m_DeviceDesc; 
	}

	const FResolution GetHalfResolution() const
	{
		FResolution fResolution = { (LONG)(this->mRS.Width * 0.5f), (LONG)(this->mRS.Height * 0.5f) };


		return fResolution;
	}

	const FResolution& GetResolution() const
	{
		return this->mRS;
	}

	const float GetResolution_Half_Width() const
	{
		float HalfWidth = static_cast<float>(this->mRS.Width * 0.5f);

		return HalfWidth;
	}

	const float GetResolution_Half_Height() const
	{
		float fHalfHeight = static_cast<float>(this->mRS.Height * 0.5f);

		return fHalfHeight;
	}

	FVector2D GetResolutionRatio() const;

public:
	void ClearBackBuffer(_float4 ClearColor);
	void ClearDepthStencill(FLOAT Depth, UCHAR Stencill);
	void SetTarget();

	void Render(float DeltaTime);

private:
	CDevice();
	virtual ~CDevice();


};
END

