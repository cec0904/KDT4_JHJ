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

bool CColliderBase::s_bRenderDebug = true;

#endif // _DEBUG

CColliderBase::CColliderBase()
	: CSceneComponent()
{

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
#ifdef _DEBUG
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
	mCollision = true;

	if (mCollisionBeginFunc)
	{
		mCollisionBeginFunc(HitPoint, Dest);
	}
}

void CColliderBase::CallCollisionEnd(CColliderBase* Dest)
{
	//mCollision = false;

	if (mCollisionEndFunc)
	{
		mCollisionEndFunc(Dest);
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

	return S_OK;
}

HRESULT CColliderBase::Render(FLOAT DeltaTime)
{
	CSceneComponent::Render(DeltaTime);

#ifdef _DEBUG
	if (!s_bRenderDebug)
		return S_OK;


	//Tranform 상수버퍼 데이터 넣어주기 
	//크기, 위치
	FMatrix		matWorld;
	FMatrix		matScale;
	FMatrix		matTranslate;
	FMatrix		matRotation;

	matScale.Scaling(m_WorldScale);

	matRotation.Identity();
	matRotation.RotationZ(m_WorldRotation.z);

	matTranslate.Translation(m_WorldPostion);


	// 월드 좌표 같이 돌리기

	//크자이공부 !!!!!
	matWorld = matScale * matRotation * matTranslate;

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
		mCBuffer->SetColor(0.f, 1.f, 0.f, 1.f);
	}

	mCBuffer->UpdateBuffer();

	//쉐이더 셋팅 
	mShader->SetShader();

	//그려라 
	mMesh->Render();
#endif // _DEBUG


	mCollision = false;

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
