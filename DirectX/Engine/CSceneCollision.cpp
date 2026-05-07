#include "pch.h"
#include "CColliderBase.h"
#include "CCollisionQuadTree.h"
#include "CSceneCollision.h"

USINGNAMESPACE(Engine)

CSceneCollision::CSceneCollision()
{

}

CSceneCollision::~CSceneCollision()
{
	CSceneCollision::Free();
}

void CSceneCollision::AddCollider(CColliderBase* Collider)
{
	if (Collider->GetColliderType() == EColliderType::Collider2D)
	{
		mColliderList2D.emplace_back(Collider);
	}
	else
	{
		mColliderList3D.emplace_back(Collider);
	}
}

BOOL CSceneCollision::Init()
{
	mQuadTree = new CCollisionQuadTree;

	if (nullptr == mQuadTree)
	{
		ERR_MSG_BOX("mQuadTree가 nullptr 입니다.");

		return FALSE;
	}


	mQuadTree->mScene = mScene;

	if (false == mQuadTree->Init())
	{
		ERR_MSG_BOX("QuadTree 초기화에 실패했습니다.");

		return FALSE;
	}

	return TRUE;
}

HRESULT CSceneCollision::Update(FLOAT DeltaTime)
{
	//mInterval 시간을 지정해야만 인터벌 사용 가능
	if (mInterval > 0.0f)
	{
		mIntervalTime += DeltaTime;

		// 안하겠다.
		if (mIntervalTime < mInterval)
		{
			return S_OK;
		}

		mIntervalTime -= mInterval;
	}

	//std::cout << "Collision Update()" << std::endl;



	//쿼드트리를 이용해서 카메라 자표를 먼저 갱신해야 한다.
	mQuadTree->Update(DeltaTime);

	size_t Size = mColliderList2D.size();

	for (size_t i = 0; i < Size;)
	{
		if (!mColliderList2D[i]->IsActive())
		{
			//그냥 덮어씌우기 
			if (i < Size - 1)
			{
				mColliderList2D[i] = mColliderList2D[Size - 1];
			}
			mColliderList2D.pop_back();
			--Size;
			continue;
		}
		else if (!mColliderList2D[i]->IsEnable())
		{
			++i;
			continue;
		}

		//쿼드트리 만들고나서 
		//여기에 쿼드트리에 등록 
		mQuadTree->AddCollider(mColliderList2D[i]);
		++i;
	}

	// 충돌검사
	mQuadTree->Collision(DeltaTime);

	return S_OK;
}

HRESULT CSceneCollision::Render(FLOAT DeltaTime)
{
	mQuadTree->Render(DeltaTime);

	return S_OK;
}

void CSceneCollision::ReturnNodePool()
{
	mQuadTree->ReturnNodePool();
}

void CSceneCollision::Free()
{
	//Safe_Delete(mQuadTree);
	SAFE_DELETE(mQuadTree)
}


