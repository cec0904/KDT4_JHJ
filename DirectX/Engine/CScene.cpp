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

USINGNAMESPACE(Engine)

CScene::CScene()
{

}

CScene::~CScene()
{
	//Safe_Delete(m_Input);
	//Safe_Delete(mCameraManager);
	//Safe_Delete(mCollision);
	//Safe_Delete(mAssetManager);

	SAFE_DELETE(mAssetManager);
	SAFE_DELETE(m_Input);
	SAFE_DELETE(mCameraManager);
	SAFE_DELETE(mCollision);
}

BOOL CScene::Init()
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

	return TRUE;
}


HRESULT CScene::Input(float DeltaTime)
{
	m_Input->Update(DeltaTime);

	return S_OK;
}


HRESULT CScene::PreUpdate(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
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
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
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

	return S_OK;
}

HRESULT CScene::PostUpdate(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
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
	mCollision->Update(DeltaTime);

	return S_OK;
}

HRESULT CScene::PreRender(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PreRender(DeltaTime);
		++iter;
	}

	return S_OK;
}

HRESULT CScene::Render(FLOAT DeltaTime)
{
#ifdef _DEBUG
	if (mDebugQuadTree == true)
	{
		mCollision->Render(DeltaTime);
	}

	ImGui::Begin("Debug Render");
	ImGui::Checkbox("Show Debug Render", &CColliderBase::mDebugCollider);

	//ImGui::Checkbox("Show QuadTree Debug Render", &CColliderBase::mDebugQuedTree);
	////ImGui::Checkbox("Debug Collision Render", &mDebugQuadTree);

	

	/// <summery>
	/// CColliderBase::mDebugCollider가 true면? mDebugQuadTree도 true로 변경해줘!
	/// 왜 CColliderBase::mDebugCollider를 먼저 켜주고, mDebugQuadTree를 키는 이유?
	/// 굳이 따지자면, CColliderBase에서 CBuffer 상수버퍼에서 색깔을 지정해주고 있기 때문이다.
	/// PS : 상수 버퍼라고 상수버퍼라고 생각하면 안된다. 바뀐 데이터를 계속 GPU로 넘겨주는 동적인 버퍼라고 생각하면 편함.
	/// </summery>
	((CColliderBase::mDebugCollider == true) ? mDebugQuadTree = true : mDebugQuadTree = false);

	/*((CColliderBase::mDebugQuedTree == true)) ? mDebugQuadTree = true : mDebugQuadTree = false;*/

	ImGui::End();
#endif // _DEBUG

	

	mCollision->ReturnNodePool();

	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->Render(DeltaTime);
		++iter;
	}

	return S_OK;
}

HRESULT CScene::PostRender(FLOAT DeltaTime)
{
	auto iter = m_ObjList.begin();
	auto iterEnd = m_ObjList.end();

	for (iter = m_ObjList.begin(); iter != iterEnd;)
	{
		if (!(*iter)->IsActive())
		{
			iter = m_ObjList.erase(iter);
			iterEnd = m_ObjList.end();
			continue;
		}
		else if (!(*iter)->IsEnable())
		{
			++iter;
			continue;
		}

		(*iter)->PostRender(DeltaTime);
		++iter;
	}

	return S_OK;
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
