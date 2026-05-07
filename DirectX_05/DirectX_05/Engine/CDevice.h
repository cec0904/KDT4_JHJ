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

	// ✅ 구조체 전체 또는 개별 요소 접근
	const FDeviceDesc* Get_DeviceDesc() const 
	{ 
		return &m_DeviceDesc; 
	}

public:
	void ClearBackBuffer(_float4 ClearColor);
	void ClearDepthStencill(FLOAT Depth, UCHAR Stencill);
	void SetTarget();

	void Render();

private:
	CDevice();
	virtual ~CDevice();


};
END

