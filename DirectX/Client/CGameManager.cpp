#include "CSceneManager.h"
#include "pch.h"
#include "CGameManager.h"

#include <Engine/CGameEngineConsole.h>
#include <Engine/CTimer.h>
#include <Engine/CDevice.h>
#include <Engine/CImGui.h>

#include <Engine/CAssetManager.h>
#include <Engine/CMeshManager.h>
#include <Engine/CMesh.h>

#include <Engine/CShaderManager.h>
#include <Engine/CShader.h>

#include <Engine/CTransformCBuffer.h>

#include <Engine/CProfileManager.h>

#include "CSceneManager.h"

#include <Engine/CRenderManager.h>
#include <Engine/CRenderState.h>
#include <Engine/CRenderStateManager.h>

TCHAR gRootPath[MAX_PATH];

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


			return E_FAIL;
		}
#endif
		if (FAILED(Engine::CDevice::Get_Instance()->Initialize(
			_WindowDesc.m_hWnd, 
			_WindowDesc.m_hInst, 
			_WindowDesc.m_WindowMode, 
			m_Desc.m_iWinSizeX, 
			m_Desc.m_iWinSizeY)))
		{
			ERR_MSG_BOX("디바이스 초기화에 실패했습니다.");

			return E_FAIL;
		}

		if (FAILED(Engine::CImGui::Get_Instance()->Initialize(_WindowDesc.m_hWnd)))
		{
			ERR_MSG_BOX("ImGui 초기화에 실패했습니다.");

			return E_FAIL;
		}

		if (FAILED(Engine::CShaderManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("쉐이더 메니저 초기화에 실패했습니다.");

			return E_FAIL;
		}

		//Render 매니져
		if (FAILED(CRenderManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("렌더 메니저 초기화에 실패했습니다.");

			return E_FAIL;
		}


		if (FAILED(Engine::CAssetManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("에셋 매니저 초기화에 실패했습니다");

			return E_FAIL;
		}

		//Collision Profile 매니져 초기화
		if (FAILED(CProfileManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("프로파일 매니저 초기화에 실패했습니다");

			return E_FAIL;
		}


		if (FAILED(Engine::CTimer::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("타이머 매니저 초기화에 실패했습니다.");

			return E_FAIL;
		}

		if (FAILED(Client::CSceneManager::Get_Instance()->Initialize()))
		{
			ERR_MSG_BOX("씬 매니저 초기화에 실패했습니다.");

			return E_FAIL;
		}

	}

	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    [Finally] CGameManager Initialize Success!\r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");

	return S_OK;
}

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
	if (FAILED(CSceneManager::Get_Instance()->Input(_fDeltaTime)))
	{
		ERR_MSG_BOX("입력 업데이트가 실패했습니다.");

		return E_FAIL;
	}

	return S_OK;
}


HRESULT CGameManager::Update(FLOAT _fDeltaTime)
{
	if (FAILED(CSceneManager::Get_Instance()->Update(_fDeltaTime)))
	{
		ERR_MSG_BOX("씬 매니저 업데이트가 실패했습니다.");

		return E_FAIL;
	}

	return S_OK;
}

HRESULT CGameManager::Collision(FLOAT _fDeltaTime)
{
	if (FAILED(CSceneManager::Get_Instance()->Collision(_fDeltaTime)))
	{
		ERR_MSG_BOX("씬 매니저 충돌(이)가 실패했습니다.");

		return E_FAIL;
	}

	return S_OK;
}

HRESULT CGameManager::Render(FLOAT _fDeltaTime)
{
	// 백버퍼/DSV 클리어 + 백버퍼 RTV 바인딩
	CDevice::Get_Instance()->ClearBackBuffer(mClearColor);
	//CDevice::Get_Instance()->ClearBackBuffer({ 1.f, 0.f, 0.f, 1.f });
	CDevice::Get_Instance()->ClearDepthStencill(1.0f, 0);
	CDevice::Get_Instance()->SetTarget();

	/// <summery>
	/// ImGui 프레임 설정
	/// </summery>
	Engine::CImGui::Get_Instance()->ImGUI_NewFrame();

	//출력
	// 블랜스테이트 셋팅
	CRenderState* AlphaBlend = CRenderManager::Get_Instance()->GetStateManager()->FindState("AlphaBlend");

	if (AlphaBlend)
	{
		AlphaBlend->SetState();
	}

	/// <summery>
	/// 게임 프레임, 데모 창 활성화
	/// </summery>
	CGameManager::View_ApplicationRender(false);

	/// <summery>
	/// 게임 씬 Render
	/// </summery>
	CSceneManager::Get_Instance()->Render(_fDeltaTime);

	/// <summery>
	/// 최종 ImGui Render 타겟 갱신
	/// </summery>
	Engine::CImGui::Get_Instance()->ImGUI_Render();

	//블렌드 스테이트 회수 
	if (AlphaBlend)
	{
		AlphaBlend->ResetState();
	}

	/// <summery>
	/// Present
	/// </summery>
	CDevice::Get_Instance()->Render();

	return S_OK;
}

void CGameManager::Free()
{
	::ReleaseDC(m_Desc.m_hWnd, m_Desc.m_hDC);
}

HRESULT CGameManager::View_ApplicationRender(const bool bPinned)
{
	ImVec2 mainWindowPos = ImGui::GetMainViewport()->Pos;
	ImVec2 mainWindowSize = ImGui::GetMainViewport()->Size;
	// 오른쪽에 배치
	ImVec2 newWindowPos = ImVec2(mainWindowPos.x + mainWindowSize.x, mainWindowPos.y);

	if (Engine::CImGui::Get_Instance()->GetRunImGui() == TRUE)
	{
		if (bPinned == true)
		{
			ImGui::SetNextWindowPos(newWindowPos, ImGuiCond_Always);
		}

		ImGui::Begin("Game Debug Info");
		ImGui::Text("Application Average %.3f ms/frame (%.1f FPS)",
			1000.0f / ImGui::GetIO().Framerate, ImGui::GetIO().Framerate);

		ImGui::Separator();

		ImGui::Checkbox("Show Demo Window", &show_demo_window);
		

		if (show_demo_window == true)
		{
			ImGui::ShowDemoWindow(&show_demo_window);
		}

		ImGui::End();
	}

	return S_OK;
}
