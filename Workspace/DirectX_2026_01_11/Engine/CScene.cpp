#include "pch.h"

#include "CScene.h"

/// <summery>
/// For Engine Component
/// </summery>
#include "CInput.h"
#include "CCameraManager.h"

#include "CColliderBase.h"
#include "CSceneCollision.h"

#include "CSceneAssetManager.h"
#include "CSceneUIManager.h"

//#include <Client/CSceneManager.h>

USINGNAMESPACE(Engine)
//USINGNAMESPACE(Client)

CScene::CScene()
{

}

CScene::~CScene()
{
	auto iter = mObjList.begin();
	auto iterEnd = mObjList.end();

	for (; iter != iterEnd; ++iter)
	{
		(*iter)->Destroy();

	}

	mObjList.clear();

	//Safe_Delete(m_Input);
	//Safe_Delete(mCameraManager);
	//Safe_Delete(mCollision);
	//Safe_Delete(mAssetManager);

	SAFE_DELETE(mAssetManager);
	SAFE_DELETE(m_Input);
	SAFE_DELETE(mCameraManager);
	SAFE_DELETE(mCollision);
	SAFE_DELETE(mUIManager)
}

BOOL CScene::Init()
{
	m_Input = new CInput;
	m_Input->mScene = this;
	if (!m_Input->Init())
	{
		//Safe_Delete(m_Input);
		SAFE_DELETE(m_Input);

		ERR_MSG_BOX("Input 초기화에 실패했습니다.");

		return FALSE;
	}

	mCameraManager = new CCameraManager;
	if (!mCameraManager->Init())
	{
		//Safe_Delete(mCameraManager);
		SAFE_DELETE(mCameraManager);

		ERR_MSG_BOX("CameraManager 초기화에 실패했습니다.");

		return FALSE;
	}

	mCollision = new CSceneCollision;
	mCollision->mScene = this;
	if (!mCollision->Init())
	{
		//Safe_Delete(mCollision);
		SAFE_DELETE(mCollision);

		ERR_MSG_BOX("Collision 초기화에 실패했습니다.");

		return FALSE;
	}

	mAssetManager = new CSceneAssetManager;
	mAssetManager->mScene = this;
	if (!mAssetManager->Init())
	{
		//Safe_Delete(mAssetManager);
		SAFE_DELETE(mAssetManager);

		ERR_MSG_BOX("AssetManager 초기화에 실패했습니다.");

		return FALSE;
	}

	mUIManager = new CSceneUIManager;
	mUIManager->mScene = this;
	if (!mUIManager->Init())
	{
		//Safe_Delete(mUIManager);
		SAFE_DELETE(mUIManager);

		ERR_MSG_BOX("UIManager 초기화에 실패했습니다.");

		return FALSE;
	}

	return TRUE;
}



BOOL CScene::Init(const char* FileName)
{
	m_Input = new CInput;
	if (!m_Input->Init())
	{
		//Safe_Delete(m_Input);
		SAFE_DELETE(m_Input);

		ERR_MSG_BOX("Input 초기화에 실패했습니다.");

		return FALSE;
	}

	mCameraManager = new CCameraManager;
	if (!mCameraManager->Init())
	{
		//Safe_Delete(mCameraManager);
		SAFE_DELETE(mCameraManager);

		ERR_MSG_BOX("CameraManager 초기화에 실패했습니다.");

		return FALSE;
	}

	mCollision = new CSceneCollision;

	mCollision->mScene = this;

	if (!mCollision->Init())
	{
		//Safe_Delete(mCollision);
		SAFE_DELETE(mCollision);

		ERR_MSG_BOX("Collision 초기화에 실패했습니다.");

		return FALSE;
	}

	mAssetManager = new CSceneAssetManager;
	mAssetManager->mScene = this;
	if (!mAssetManager->Init())
	{
		//Safe_Delete(mAssetManager);
		SAFE_DELETE(mAssetManager);

		ERR_MSG_BOX("AssetManager 초기화에 실패했습니다.");

		return FALSE;
	}

	mUIManager = new CSceneUIManager;
	mUIManager->mScene = this;
	if (!mUIManager->Init())
	{
		//Safe_Delete(mUIManager);
		SAFE_DELETE(mUIManager);

		ERR_MSG_BOX("UIManager 초기화에 실패했습니다.");

		return FALSE;
	}

	return TRUE;
}


HRESULT CScene::Input(FLOAT DeltaTime)
{
	m_Input->Update(DeltaTime);

	return S_OK;
}


HRESULT CScene::PreUpdate(FLOAT DeltaTime)
{
	std::list<CSharedPtr<CSceneObject>>::iterator iter;
	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();

	for (iter = mObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = mObjList.erase(iter);
			iterEnd = mObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PreUpdate(DeltaTime);
		++iter;
	}

	return S_OK;
}

HRESULT CScene::Update(FLOAT DeltaTime)
{
	std::list<CSharedPtr<CSceneObject>>::iterator iter;
	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();

	for (iter = mObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = mObjList.erase(iter);
			iterEnd = mObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Update(DeltaTime);
		++iter;
	}

	mCameraManager->Update(DeltaTime);

	//UI 매니져 업데이트
	mUIManager->Update(DeltaTime);

	return S_OK;
}

HRESULT CScene::PostUpdate(FLOAT DeltaTime)
{
	std::list<CSharedPtr<CSceneObject>>::iterator iter;
	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();

	for (iter = mObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = mObjList.erase(iter);
			iterEnd = mObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PostUpdate(DeltaTime);
		++iter;
	}

	return S_OK;
}

HRESULT CScene::Collision(FLOAT DeltaTime)
{
	// SceneCollsion이 해당 씬의 충돌을 모두 관리하게 한다!! 
	// 콜리전도 조만간 수정 할것이다 .
	mCollision->Update(DeltaTime, mUIManager, m_Input);

	//UI 충돌 호출순서
	//Scene -> SceneCollision -> SceneUIManager -> UserWidget -> Common UI들 충돌검사를 한다. 

	return S_OK;
}

// HRESULT CScene::PreRender(FLOAT DeltaTime)
// {
// 	std::list<CSharedPtr<CSceneObject>>::iterator iter;
// 	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();
// 
// 	for (iter = mObjList.begin(); iter != iterEnd;)
// 	{
// 		if (!(*iter)->IsActive())
// 		{
// 			iter = mObjList.erase(iter);
// 			iterEnd = mObjList.end();
// 			continue;
// 		}
// 		else if (!(*iter)->IsEnable())
// 		{
// 			++iter;
// 			continue;
// 		}
// 
// 		(*iter)->PreRender(DeltaTime);
// 		++iter;
// 	}
// 
// 	return S_OK;
// }

HRESULT CScene::Render(FLOAT DeltaTime)
{
#ifdef _DEBUG
	if (CColliderBase::mDebugQuadTree == true)
	{
		mCollision->Render(DeltaTime);
	}
	
#endif // _DEBUG

	mCollision->ReturnNodePool();

	/*std::list<CSharedPtr<CSceneObject>>::iterator iter;
	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();

	for (iter = mObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = mObjList.erase(iter);
			iterEnd = mObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Render(DeltaTime);
		++iter;
	}*/

	return S_OK;
}

// HRESULT CScene::PostRender(FLOAT DeltaTime)
// {
// 	std::list<CSharedPtr<CSceneObject>>::iterator iter;
// 	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();
// 
// 	for (iter = mObjList.begin(); iter != iterEnd;)
// 	{
// 		if (!(*iter)->IsActive())
// 		{
// 			iter = mObjList.erase(iter);
// 			iterEnd = mObjList.end();
// 			continue;
// 		}
// 		else if (!(*iter)->IsEnable())
// 		{
// 			++iter;
// 			continue;
// 		}
// 
// 		(*iter)->PostRender(DeltaTime);
// 		++iter;
// 	}
// 
// 	return S_OK;
// }

HRESULT CScene::SceneDebugRender(FLOAT DeltaTime)
{
#ifdef _DEBUG
	ImGui::Begin("Debug Option");

	// ===== 쿼드트리 옵션 =====
	ImGui::Separator();
	ImGui::Text("QuadTree Options");
	ImGui::Checkbox("Show QuadTree Grid", &CColliderBase::mDebugQuadTree);
	ImGui::ColorEdit4("QuadTree Color", (float*)&CColliderBase::mQuadTreeColor);  // 색상 선택 

	// ===== 충돌체 옵션 =====
	ImGui::Separator();
	ImGui::Text("Collider Options");
	ImGui::Checkbox("Show Collider Box", &CColliderBase::mDebugCollider);
	ImGui::ColorEdit4("Collider Color", (float*)&CColliderBase::mColliderColor);  // 색상 선택

	ImGui::End();
#endif // _DEBUG

	std::list<CSharedPtr<CSceneObject>>::iterator iter;
	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();

	for (iter = mObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = mObjList.erase(iter);
			iterEnd = mObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->SceneDebugRender(DeltaTime);
		++iter;
	}

	return S_OK;
}

void CScene::OnFadeOutFinished()
{

}

void CScene::ProcessCSceneChangeCheck()
{

}


void CScene::RenderUI(FLOAT DeltaTime)
{
	mUIManager->Render(DeltaTime);
}

void CScene::EndFrame(FLOAT DeltaTime)
{
	std::list<CSharedPtr<CSceneObject>>::iterator iter;
	std::list<CSharedPtr<CSceneObject>>::iterator iterEnd = mObjList.end();

	for (iter = mObjList.begin(); iter != iterEnd; ++iter)
	{
		(*iter)->EndFrame(DeltaTime);
	}
}

///// <summary>
///// 생성된 오브젝트 리스트에서, 문자열을 이용하여, CSceneObject 반환
///// </summary>
///// <param name="Name">찾을 문자열</param>
///// <returns>제일 첫 번쨰로 찾은 문자열의 CSceneObject 주소를 반환스~~~</returns>
//CSceneObject* CScene::FindObjectByName(const std::string& Name)
//{
//	for (auto iter = m_ObjList.begin(); iter != m_ObjList.end(); ++iter)
//	{
//		CSceneObject* obj = iter->operator->();
//		if (!obj)
//			continue;
//
//		if (!obj->IsActive() || !obj->IsEnable())
//			continue;
//
//		if (obj->GetName() == Name)
//			return obj;
//	}
//	return nullptr;
//}
