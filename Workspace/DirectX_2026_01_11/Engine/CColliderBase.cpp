#include "pch.h"
#include "CScene.h"
#include "CSceneCollision.h"

#include "CColliderBase.h"

#include "CProfileManager.h"

#include "CTransformCBuffer.h"
#include "CColliderCBuffer.h"

#include "CMesh.h"
#include "CMeshManager.h"

#include "CShader.h"
#include "CShaderManager.h"

#include "CAssetManager.h"
#include "CCameraManager.h"

using namespace Engine;

#ifdef _DEBUG
bool CColliderBase::mDebugCollider = false;
bool CColliderBase::mDebugQuadTree = false;

Engine::FVector4D CColliderBase::mQuadTreeColor = {0.0f, 0.0f, 1.0f, 1.0f};
Engine::FVector4D CColliderBase::mColliderColor = { 0.0f, 1.0f, 0.0f, 1.0f };

float CColliderBase::mQuadTreeThickness = 1.0f;
float CColliderBase::mColliderThickness = 1.0f;

#endif // _DEBUG

CColliderBase::CColliderBase()
	: CSceneComponent()
{
#ifdef _DEBUG
	mRenderType = EComponentRender::Render;
#endif
}

CColliderBase::CColliderBase(const CColliderBase& Prototype)
	: CSceneComponent(Prototype)
{

}

CColliderBase::CColliderBase(CColliderBase&& Prototype) noexcept
	: CSceneComponent(Prototype)
{

}

CColliderBase::~CColliderBase()
{
	auto iter = mCollisionObjects.begin();
	auto iterEnd = mCollisionObjects.end();

	for (; iter != iterEnd; ++iter)
	{
		iter->first->CallCollisionEnd(this);
	}

#ifdef _DEBUG

	//Safe_Delete(mTransformCBuffer);
	//Safe_Delete(mCBuffer);

	SAFE_DELETE(mTransformCBuffer);
	SAFE_DELETE(mCBuffer);
#endif // _DEBUG
}

void CColliderBase::SetCollisionProfile(const std::string& Name)
{

	mProfile = CProfileManager::Get_Instance()->FindProfile(Name);
}

void CColliderBase::CallCollisionBegin(const FVector3D& HitPoint, CColliderBase* Dest)
{
	// 충돌이 시작된 것이므로, 충돌목록에 추가해준다.
	AddCollisionObject(Dest);

	mCollision = true;

	if (mCollisionBeginFunc)
	{
		mCollisionBeginFunc(HitPoint, Dest);
	}
}

void CColliderBase::CallCollisionOverlap(const FVector3D& HitPoint, CColliderBase* Dest)
{
	// 충돌이 시작된 것이므로, 충돌목록에 추가해준다.
	AddCollisionObject(Dest);

	mCollision = true;

	if (mCollisionOverlapFunc)
	{
		mCollisionOverlapFunc(HitPoint, Dest);
	}
}

void CColliderBase::CallCollisionEnd(CColliderBase* Dest)
{
	// Dest와 충돌이 끝났으므로, 목록에서 제거해준다.
	EraseCollisionObject(Dest);

	// mCollisionObjects가 empty라면, 누구와도 충돌하고 있지 않은 것이다.
	if (mCollisionObjects.empty())
	{
		mCollision = false;
	}


	if (mCollisionEndFunc)
	{
		mCollisionEndFunc(Dest);
	}
}

void CColliderBase::AddCollisionObject(CColliderBase* Collider)
{
	// 언오더드 맵(한정) 임의접근이 가능하다.
	// 해당 키 값이 없을 경우 노드를 하나 새로 만들고, 있을 경우 해당 노드를 가져온다.
	mCollisionObjects[Collider] = true;

}

bool CColliderBase::CheckCollisionObject(CColliderBase* Collider)
{
	auto iter = mCollisionObjects.find(Collider);

	if (iter == mCollisionObjects.end())
	{
		return false;
	}

	return true;
}

void CColliderBase::EraseCollisionObject(CColliderBase* Collider)
{
	mCollisionObjects.erase(Collider);
}


void CColliderBase::CheckCollisionList()
{
	// 삭제할 대상들을 담을 임시 벡터
	std::vector<CColliderBase*> vecErase;

	// 1. 현재 충돌 목록을 순회
	for (auto& pair : mCollisionObjects)
	{
		CColliderBase* pOther = pair.first;
		FVector3D vHitPoint;

		// 상대방이 죽었거나, 비활성이거나, 물리적으로 충돌이 끝났다면
		if (!pOther->IsActive() || !pOther->IsEnable() || !Collision(vHitPoint, pOther))
		{
			// 삭제 목록에 추가 (여기서 바로 지우면 iterator 무효화됨)
			vecErase.push_back(pOther);
		}
		else
		{
			// [중요] 여전히 충돌 중이라면 Overlap 호출
			// 쿼드트리 노드가 달라져서 검사가 누락되는 경우를 대비해 여기서 호출해줍니다.
			// (Begin은 최초 충돌 시 쿼드트리에서 호출되므로 여기선 Overlap만 챙기면 됨)
			this->CallCollisionOverlap(vHitPoint, pOther);
		}
	}

	// 2. 충돌 종료 처리 (End)
	for (CColliderBase* pTarget : vecErase)
	{
		// 나에게서 상대를 지우고 (End 호출)
		this->CallCollisionEnd(pTarget);

		// 상대방에게서도 나를 지워준다 (양방향 해제)
		// 상대방도 자신의 Update에서 체크하겠지만, 즉각적인 반응을 위해 여기서도 호출
		pTarget->CallCollisionEnd(this);
	}
}


bool CColliderBase::SetInteraction(
	const std::string& Name,
	ECollisionChannel Channel,
	ECollisionInteraction Interaction)
{
	mProfile = CProfileManager::Get_Instance()->FindProfile(Name);

	if (nullptr == mProfile)
	{
		return false;
	}

	mProfile->mInteraction[ENUMCLASS(Channel)] = Interaction;

	return true;
}



BOOL CColliderBase::Init()
{
	if (!__super::Init())
	{
		return FALSE;
	}

	SetCollisionProfile("Default");

	mScene->GetCollision()->AddCollider(this);

#ifdef _DEBUG
	mShader = CShaderManager::Get_Instance()->FindShader("FrameMeshShader");

	// 상수버퍼
	mTransformCBuffer = new CTransformCBuffer();
	mTransformCBuffer->Init();

	// 상수버퍼
	mCBuffer = new CColliderCBuffer();
	mCBuffer->Init();
	mCBuffer->SetColor(0.0f, 1.0f, 0.0f, 1.0f);
#endif // _DEBUG

	return TRUE;
}

BOOL CColliderBase::Init(const char* FileName)
{
	if (!__super::Init(FileName))
	{
		return FALSE;
	}

	SetCollisionProfile("Default");

	mScene->GetCollision()->AddCollider(this);

#ifdef _DEBUG
	mShader = CShaderManager::Get_Instance()->FindShader("FrameMeshShader");

	// 상수버퍼
	mTransformCBuffer = new CTransformCBuffer();
	mTransformCBuffer->Init();

	// 상수버퍼
	mCBuffer = new CColliderCBuffer();
	mCBuffer->Init();
	mCBuffer->SetColor(0.0f, 1.0f, 0.0f, 1.0f);
#endif // _DEBUG

	return TRUE;
}

HRESULT CColliderBase::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderBase::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	CheckCollisionList();

	return S_OK;
}
HRESULT CColliderBase::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}
HRESULT CColliderBase::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CColliderBase::PreRender(FLOAT DeltaTime)
{
	CSceneComponent::PreRender(DeltaTime);

	//// mCollisionObjects가 empty라면, 누구와도 충돌하고 있지 않은 것이다.
	//if (mCollisionObjects.empty())
	//{
	//	mCollision = false;
	//}


	return S_OK;
}

HRESULT CColliderBase::Render(FLOAT DeltaTime)
{
	CSceneComponent::Render(DeltaTime);

#ifdef _DEBUG

	if (mDebugCollider == false || mColliderShape == EColliderShape::Pixel2D)
	{
		return S_OK;
	}

	//Tranform 상수버퍼 데이터 넣어주기 
	//크기, 위치
	FMatrix matScale;
	FMatrix	matRot;
	FMatrix	matTranslate;
	FMatrix	matWorld;

	matScale.Scaling(m_WorldScale);

	if (mEnableRotation)
	{
		matRot.Rotation(m_WorldRotation);
	}

	matTranslate.Translation(m_WorldPostion);

	//크자이공부 !!!!!
	matWorld = matScale * matRot * matTranslate;

	FMatrix matView, matProj;
	matView = mScene->GetCameraManager()->GetViewMatrix();
	matProj = mScene->GetCameraManager()->GetProjMatrix();

	mTransformCBuffer->SetWorldMatrix(matWorld);
	mTransformCBuffer->SetViewMatrix(matView);
	mTransformCBuffer->SetProjMatrix(matProj);

	mTransformCBuffer->UpdateBuffer();


	// 상수버퍼들 업데이트
	//Collider 상수버퍼 데이터 넣어주기
	//충돌 중 : 빨강 
	if (mCollision)
	{
		mCBuffer->SetColor(1.f, 0.f, 0.f, 1.f);

	}
	else
	{
		//충돌 X : 초록 
		mCBuffer->SetColor(
			CColliderBase::GetColliderColor().x, 
			CColliderBase::GetColliderColor().y, 
			CColliderBase::GetColliderColor().z, 
			CColliderBase::GetColliderColor().w
		);
	}

	mCBuffer->UpdateBuffer();

	//쉐이더 셋팅 
	mShader->SetShader();

	//그려라 
	mMesh->Render();
#endif // _DEBUG


	//mCollision = false;

	return S_OK;
}
HRESULT CColliderBase::PostRender(FLOAT DeltaTime)
{
	CSceneComponent::PostRender(DeltaTime);

	return S_OK;
}

CColliderBase* CColliderBase::Clone()
{
	return nullptr;
}

void CColliderBase::EraseOwner()
{
	if (mCollisionBeginFunc && mBeginObj == GetOwner())
	{
		mCollisionBeginFunc = nullptr;
	}

	if (mCollisionEndFunc && mEndObj == GetOwner())
	{
		mCollisionEndFunc = nullptr;
	}

	if (mCollisionOverlapFunc && mOverlapObj == GetOwner())
	{
		mCollisionOverlapFunc = nullptr;
	}
}

Engine::FPixelColor CColliderBase::GetPixelColor(const FVector2D& WorldPos) const
{
	return Engine::FPixelColor(0, 0, 0, 0);
}
