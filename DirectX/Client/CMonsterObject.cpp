#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CSharedPtr.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CScene.h>
#include <Engine/CObjectSpawnPoint.h>

//#include <Engine/CColliderAABB2D.h>
//#include <Engine/CColliderSphere2D.h>
#include <Engine/CColliderOBB2D.h>

/// <summery>
/// For this
/// </summery>

#include "CMonsterObject.h"


USINGNAMESPACE(Engine)

CMonsterObject::CMonsterObject()
	: CSceneObject()
{

}

CMonsterObject::CMonsterObject(const CMonsterObject& Prototype)
	: CSceneObject(Prototype)
{

}

CMonsterObject::CMonsterObject(CMonsterObject&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CMonsterObject::~CMonsterObject()
{

}

BOOL CMonsterObject::Init()
{
	CSceneObject::Init();
	mRoot = CreateComponent<Engine::CStaticMeshComponent>();
	//mBody = CreateComponent<Engine::CColliderAABB2D>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();
	//mBody = CreateComponent<Engine::CColliderOBB2D>();


	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");
	mRoot->SetWorldScale(100.0f, 100.0f, 1.5f);

	SetRootComponent(mRoot);

	mRoot->AddChild(mBody);
	//mBody->SetBoxSize(100.0f, 100.0f);
	mBody->SetRadius(50.0f);
	mBody->SetCollisionProfile("Monster");
	mBody->SetCollisionBeginFunc<CMonsterObject>(this, &CMonsterObject::CollisionMonster);
	mBody->SetCollisionEndFunc<CMonsterObject>(this, &CMonsterObject::CollisionMonsterEnd);
	mBody->SetCollisionOverlapFunc<CMonsterObject>(this, &CMonsterObject::CollisionMonsterOverlap);


	return TRUE;
}

HRESULT CMonsterObject::Update(float DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	this->mDamageDuration -= DeltaTime;
	
	return S_OK;
}

HRESULT CMonsterObject::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CMonsterObject::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CMonsterObject::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

void CMonsterObject::CollisionMonster(const FVector3D& HitPont, class CColliderBase* Dest)
{
	std::cout << "CollisionMonsterBegin" << std::endl;
}

void CMonsterObject::CollisionMonsterEnd(class CColliderBase* Dest)
{
	std::cout << "CollisionMonsteEnd" << std::endl;
}

void CMonsterObject::CollisionMonsterOverlap(const FVector3D& HitPont, CColliderBase* Dest)
{
	CSceneObject* pOwner = Dest->GetOwner();

	if (nullptr != pOwner)
	{
		if (0 == std::strcmp(pOwner->GetName(), "SustaunedDamageBullet") )
		{
			if (this->mDamageDuration <= 0)
			{
				std::cout << "데미지 중" << std::endl;
				//Dest->GetOwner()->Damage(1.f, this);
				// SetSubDamage(1);
				this->Damage(1.0f, pOwner);
				this->mDamageDuration = 1.0f;
			}
		}
	}
}

float CMonsterObject::Damage(float Attack, CSceneObject* Obj)
{
	float Dmg = CSceneObject::Damage(Attack, Obj);

	mHP -= (int)Dmg;

	if (mHP <= 0)
	{
		if (mSpawnPoint != nullptr)
		{
			mSpawnPoint->ClearObject();
		}

		Destroy();
	}

	return Dmg;
}
