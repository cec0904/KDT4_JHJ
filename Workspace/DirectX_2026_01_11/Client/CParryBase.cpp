#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CTexture.h>


#include "CBossExplosion.h"
#include "CTarget.h"
#include "CParryBase.h"

USINGNAMESPACE(Engine);
USINGNAMESPACE(Client);

// static 멤버 변수 초기화
CParryBase::ParryBead CParryBase::s_CurrentActiveBead = CParryBase::ParryBead::Frist_Bead;

CParryBase::CParryBase()
	: CSceneObject()
{
}

CParryBase::CParryBase(const CParryBase& Prototype)
	: CSceneObject(Prototype)
	, m_BeadId(Prototype.m_BeadId)
{

}

CParryBase::CParryBase(CParryBase&& Prototype) noexcept
	: CSceneObject(Prototype)
	, m_BeadId(Prototype.m_BeadId)
{

}

CParryBase::~CParryBase()
{

}

BOOL CParryBase::Init()
{
	CSceneObject::Init();

	

	return TRUE;
}

BOOL CParryBase::Init(const char* FileName)
{
	CSceneObject::Init(FileName);


	return TRUE;
}

HRESULT CParryBase::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CParryBase::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);


	return S_OK;
}

HRESULT CParryBase::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);


	return S_OK;
}

HRESULT CParryBase::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void Client::CParryBase::InitializeBeads()
{
	s_CurrentActiveBead = ParryBead::Frist_Bead;
}

void Client::CParryBase::UpdateBead()
{
	// FirstBead가 현재 켜져있어?
	if (s_CurrentActiveBead == ParryBead::Frist_Bead)
	{
		// SecondBead를 켜줘
		s_CurrentActiveBead = ParryBead::Second_Bead;
	}
	// SecondBead가 켜져있어?
	else if (s_CurrentActiveBead == ParryBead::Second_Bead)
	{
		// ThirdBead를 켜줘
		s_CurrentActiveBead = ParryBead::Third_Bead;
	}
	// ThirdBead가 켜져있어?
	else if (s_CurrentActiveBead == ParryBead::Third_Bead)
	{
		// FirstBead를 켜줘
		s_CurrentActiveBead = ParryBead::Frist_Bead;
	}
}

Client::CParryBase::ParryBead Client::CParryBase::GetCurrentActiveBead()
{
	return s_CurrentActiveBead;
}

void CParryBase::CollisionCParryBegin(const FVector3D& HitPoint, CColliderBase* Dest)
{
	
}

void CParryBase::CollisionCParryOverLap(const FVector3D& HitPoint, CColliderBase* Dest)
{

}

void CParryBase::CollisionCParryEnd(CColliderBase* Dest)
{

}






