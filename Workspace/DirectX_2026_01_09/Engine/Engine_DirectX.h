#pragma once

#include <wrl.h>
#include <d3d11.h>         // D3D11 핵심 인터페이스
#include <d3dcompiler.h>   // 셰이더 컴파일용
#include <dxgi.h>          // 스와체인, 디스플레이 관련

// Dx2D
//Dx 2d 헤더
#include <d2d1.h>

//dwirte 헤더파일
//#include <dwrite.h>	// Window 7이상 지원 
//#include <dwrite_1.h>	// Window 8이상 지원 
//#include <dwrite_2.h>	// Window 8.1이상 지원 
#include <dwrite_3.h>	// Window 10 기능 이상 지원 

// For FX11
#include <EngineSDK/Header/Effects11/d3dx11effect.h>

// For DirectX_Tex
#include <EngineSDK/Header/DirectXTex/DirectXTex.h>
#include <EngineSDK/Header/DirectXTex/DirectXTex.inl>



// Direct3D 11 핵심 라이브러리
#pragma comment(lib, "d3d11.lib")
// HLSL 셰이더 컴파일러 (왜? 쉐이더는 hlsl이라는 언어로 작성되기 떄문이다.
#pragma comment(lib, "d3dcompiler.lib") 
// DXGI (스왑 체인, 디스플레이 등)
#pragma comment(lib, "dxgi.lib")

//Dx 2D 라이브러리
#pragma comment(lib, "d2d1.lib")
// 폰트 텍스트 사용하기 위한 라이브러리
#pragma comment(lib, "dwrite.lib")


// For DirectX_Effects11
#if defined(_DEBUG)
#pragma comment(lib, "../EngineSDK/Lib/Effects11/Effects11d.lib")
#else
#pragma comment(lib, "../EngineSDK/Lib/Effects11/Effects11.lib")
#endif

// For DirectX_DirectXTK
#if defined(_DEBUG)
#pragma comment(lib, "../EngineSDK/Lib/DirectXTK/DirectXTKd.lib")
#else
#pragma comment(lib, "../EngineSDK/Lib/DirectXTK/DirectXTK.lib")
#endif

// For DirectX_DirectXTex
#if defined(_DEBUG)
#pragma comment(lib, "../EngineSDK/Lib/DirectXTex/DirectXTexd.lib")
#else
#pragma comment(lib, "../EngineSDK/Lib/DirectXTex/DirectXTex.lib")
#endif

