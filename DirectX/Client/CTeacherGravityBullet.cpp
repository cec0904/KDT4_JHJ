#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CScene.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CColliderSphere2D.h>

/// <summery>
/// For this
/// </summery>
#include "CTeacherGravityBullet.h"

/// <summery>
/// For Monster
/// </summery>
#include "CMonsterObject.h"

//using namespace Engine;
//using namespace Client;
USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTeacherGravityBullet::CTeacherGravityBullet()
{

}

CTeacherGravityBullet::CTeacherGravityBullet(const CTeacherGravityBullet& Prototype)
{

}

CTeacherGravityBullet::CTeacherGravityBullet(CTeacherGravityBullet&& Prototype) noexcept
{

}

CTeacherGravityBullet::~CTeacherGravityBullet()
{

}

BOOL CTeacherGravityBullet::Init()
{
	if (CSceneObject::Init() == FALSE)
	{
		ERR_MSG_BOX("CSceneObject::Init() 실패!");
	}

	this->mRoot		=		CreateComponent<Engine::CStaticMeshComponent>();
	this->mMovement =		CreateComponent<Engine::CMovementComponent>();
	this->mBody		=		CreateComponent<Engine::CColliderSphere2D>();


	this->mRoot->SetMesh("CenterRect");
	this->mRoot->SetShader("ColorMeshShader");
	this->mRoot->SetWorldScale(50.0f, 50.0f);
	this->SetRootComponent(this->mRoot);

	this->mMovement->SetUpdateComponent(this->mRoot);
	this->mMovement->SetMoveAxis(EAxis::Y);
	this->mMovement->SetMoveSpeed(500.0f);

	this->mRoot->AddChild(this->mBody);

	this->mBody->SetRadius(mRange);
	mBody->SetCollisionProfile("PlayerAttack");

	// Body

	return TRUE;
}

BOOL CTeacherGravityBullet::Init(const char* FileName)
{
	if (CSceneObject::Init(FileName) == FALSE)
	{
		ERR_MSG_BOX("CSceneObject::Init(FileName) 실패!");
	}

	return TRUE;
}

HRESULT CTeacherGravityBullet::PreUpdate(FLOAT DeltaTime)
{
	if (FAILED(CSceneObject::PreUpdate(DeltaTime)))
	{
		ERR_MSG_BOX("CSceneObject::PreUpdate(DeltaTime) 실패");
	}

	

	return S_OK;
}

HRESULT CTeacherGravityBullet::Update(FLOAT DeltaTime)
{
	if (FAILED(CSceneObject::Update(DeltaTime)))
	{
		ERR_MSG_BOX("CSceneObject::Update(DeltaTime) 실패");
	}

	this->mDistance -= this->mMovement->GetMoveDistance();

	if (this->mDistance <= 0.f)
	{
		this->mDuration -= DeltaTime;

		if (this->mDuration <= 0)
		{
			//총알 삭제 
			this->Destroy();
		}

		//총알이동 스탑 
		this->mMovement->SetEnable(false);

		std::list<Engine::CSharedPtr<CMonsterObject>> MonsterList;

		this->m_Scene->FindObjectsFromType<CMonsterObject>(MonsterList);

		//auto iter = MonsterList.begin();
		//auto iterEnd = MonsterList.end()
		std::list<Engine::CSharedPtr<CMonsterObject>>::iterator iter = MonsterList.begin();
		std::list<Engine::CSharedPtr<CMonsterObject>>::iterator iterEnd = MonsterList.end();

		for (; iter != iterEnd; ++iter)
		{
			//몬스터 위치
			Engine::FVector3D Pos = (*iter)->GetWorldPosition();

			//몬스터랑 내 위치 거리
			FLOAT dist = Pos.Distance(GetWorldPosition());

			if (dist <= this->mRange)
			{
				Engine::FVector3D MoveDir;

				switch (this->mGravityType)
				{
				case EGravityType::PULL:
				{
					// 몬스터 -> 총알 : 방향벡터
					MoveDir = (GetWorldPosition() - Pos);
					break;
				}
				case EGravityType::PUSH:
				{
					// 총알 -> 몬스터 : 방향벡터 
					MoveDir = (Pos - GetWorldPosition());
					break;
				}
				}

				MoveDir.Normalize();

				//(*iter) 반복자가 가리키는 데이터 
				(*iter)->AddWorldPos(MoveDir * this->mGravitySpeed * DeltaTime);
			}
		}
	}

	return S_OK;
}
