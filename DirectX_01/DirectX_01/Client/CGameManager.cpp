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
	CDevice::Get_Instance()->ClearBackBuffer({0.0f, 0.0f, 0.3f, 1.0f});
	CDevice::Get_Instance()->ClearDepthStencill(1.0f, 0);
	CDevice::Get_Instance()->SetTarget();

	CSceneManager::Get_Instance()->Render(_fDeltaTime);

	/*{
		// 준비된 도화지에 출력 
		static CTransformCBuffer buffer;
		static FVector3D Pos;
		static FVector3D Rot;

		Pos.z = 5.f;

		//임시로 키입력 
		if (GetAsyncKeyState('W') & 0x8000)
		{
			Pos.y += 0.5f * _fDeltaTime;
		}
		if (GetAsyncKeyState('S') & 0x8000)
		{
			Pos.y -= 0.5f * _fDeltaTime;
		}
		if (GetAsyncKeyState('D') & 0x8000)
		{
			Rot.z += 90.f * _fDeltaTime;
		}
		if (GetAsyncKeyState('A') & 0x8000)
		{
			Rot.z -= 90.f * _fDeltaTime;
		}

		buffer.Init();

		FMatrix matWorld, matProj;
		FMatrix matScale, matRot, matTranslate;

		matScale.Scaling(5.f, 5.f, 0.5f);
		matRot.Rotation(Rot);
		matTranslate.Translation(Pos);

		matWorld = matScale * matRot * matTranslate;
		//원근 투영 행렬을 만들어준다. 
		//시야각, 종횡비, 근평원, 원평원
		matProj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XMConvertToRadians(90.f), 1280.f / 720.f, 0.5f, 1000.f);

		buffer.SetWorldMatrix(matWorld);
		buffer.SetProjMatrix(matProj);
		buffer.UpdateBuffer();

		CSharedPtr<CShader> Shader = CShaderManager::Get_Instance()->FindShader("ColorMeshShader");
		CSharedPtr<CMesh> Mesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("CenterRect");

		Shader->SetShader();
		Mesh->Render();
	}*/
	

	// 도화지에 다 그렸으면 출력
	CDevice::Get_Instance()->Render();

	return S_OK;
}

void CGameManager::Free()
{
	::ReleaseDC(m_Desc.m_hWnd, m_Desc.m_hDC);
}



