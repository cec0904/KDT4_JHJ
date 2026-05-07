#include "CSceneManager.h"
#include "pch.h"
#include "CGameManager.h"

#include <Engine/CGameEngineConsole.h>
#include <Engine/CTimer.h>
#include <Engine/CDevice.h>

#include <Engine/CAssetManager.h>
#include <Engine/CMeshManager.h>
#include <Engine/CMesh.h>

#include <Engine/CShaderManager.h>
#include <Engine/CShader.h>

#include <Engine/CTransformCBuffer.h>
#include "CSceneManager.h"

IMPLEMENT_SINGLETON(CGameManager)

CGameManager::CGameManager()
{
	
}

CGameManager::~CGameManager()
{
	CGameManager::Free();
}

HRESULT CGameManager::Initialize(const WINDOW_DESC& _WindowDesc)
{
	{
		CGameManager::Set_WinDesc(_WindowDesc);

#if defined(_DEBUG)
		// 순서 지키자
		if (FAILED(Engine::CGameEngineConsole::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("콘솔 초기화에 실패했습니다.");
		}
#endif
		if (FAILED(Engine::CDevice::Get_Instance()->Initialize(_WindowDesc.m_hWnd, _WindowDesc.m_hInst, _WindowDesc.m_WindowMode, m_Desc.m_iWinSizeX, m_Desc.m_iWinSizeY)))
		{
			ERR_MSG_BOX("디바이스 초기화에 실패했습니다.");
		}

		if (FAILED(Engine::CShaderManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("쉐이더 메니저 초기화에 실패했습니다.");
		}

		if (FAILED(Engine::CAssetManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("에셋 매니저 초기화에 실패했습니다");
		}

		if (FAILED(Engine::CTimer::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("타이머 매니저 초기화에 실패했습니다.");
		}

		if (FAILED(Client::CSceneManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("씬 매니저 초기화에 실패했습니다.");
		}

		// Setup Dear ImGui context
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		ImGuiIO& io = ImGui::GetIO(); (void)io;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls



		// Setup Dear ImGui style
		ImGui::StyleColorsDark();
		//ImGui::StyleColorsLight();

		// Setup Platform/Renderer backends
		ImGui_ImplWin32_Init(_WindowDesc.m_hWnd);
		ImGui_ImplDX11_Init(CDevice::Get_Instance()->Get_Device(), CDevice::Get_Instance()->Get_Context());

		
		// Setup scaling
		ImGuiStyle& style = ImGui::GetStyle();
		style.ScaleAllSizes(_WindowDesc.m_MainScale);        // Bake a fixed style scale. (until we have a solution for dynamic style scaling, changing this requires resetting Style + calling this again)
		style.FontScaleDpi = _WindowDesc.m_MainScale;        // Set initial font scale. (using io.ConfigDpiScaleFonts=true makes this unnecessary. We leave both here for documentation purpose)

	}

	return S_OK;
}

/// <summary>
/// CMainApp
/// </summary>
void CGameManager::Logic()
{
	FLOAT DeltaTime = Engine::CTimer::Get_Instance()->Update();

	if (FAILED(CGameManager::Input(DeltaTime))) // 입력
	{
		ERR_MSG_BOX("Input Error");
	}

	if (FAILED(CGameManager::Update(DeltaTime))) // Update()
	{
		ERR_MSG_BOX("Update Error");
	}

	if (FAILED(CGameManager::Collision(DeltaTime))) // 충돌 체크
	{
		ERR_MSG_BOX("Collision Error");
	}

	if (FAILED(CGameManager::Render(DeltaTime))) // Render
	{
		ERR_MSG_BOX("Render Error");
	}

}
/// <summary>
/// 입력처리
/// </summary>
/// <param name="_fDeltaTime">한 Logic을 돌리는 시간</param>
/// <returns></returns>
HRESULT CGameManager::Input(FLOAT _fDeltaTime)
{
	CSceneManager::Get_Instance()->Input(_fDeltaTime);

	return S_OK;
}


HRESULT CGameManager::Update(FLOAT _fDeltaTime)
{
	CSceneManager::Get_Instance()->Update(_fDeltaTime);

	return S_OK;
}

HRESULT CGameManager::Collision(FLOAT _fDeltaTime)
{
	CSceneManager::Get_Instance()->Collision(_fDeltaTime);

	return S_OK;
}

HRESULT CGameManager::Render(FLOAT _fDeltaTime)
{
	// 백버퍼/DSV 클리어 + 백버퍼 RTV 바인딩
	CDevice::Get_Instance()->ClearBackBuffer({ 0.0f, 0.0f, 0.3f, 1.0f });
	CDevice::Get_Instance()->ClearDepthStencill(1.0f, 0);
	CDevice::Get_Instance()->SetTarget();

	// ImGui 프레임 시작
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	// 게임 씬 렌더링
	CSceneManager::Get_Instance()->Render(_fDeltaTime);

	


	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	// Present
	CDevice::Get_Instance()->Render();

	return S_OK;
}

void CGameManager::Free()
{
	::ReleaseDC(m_Desc.m_hWnd, m_Desc.m_hDC);
}



