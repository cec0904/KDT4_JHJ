#include "pch.h"
/// <summery>
/// For Engine
/// </summery>
#include <Engine/CSharedPtr.h>
#include <Engine/CScene.h>
#include <Engine/CStaticMeshComponent.h> 
#include <Engine/CColliderAABB2D.h>
#include <Engine/CColliderOBB2D.h>
#include <Engine/CMovementComponent.h>

/// <summery>
/// For Client
/// </summery>

#include "CSpriteEffect.h"

#include "CBulletObject.h"
#include "CPlayerObject.h"
//#include "CPeashooter.h"



USINGNAMESPACE(Client)

CBulletObject::CBulletObject()
	:CSceneObject()
{
}

CBulletObject::CBulletObject(const CBulletObject& Prototype)
	:CSceneObject(Prototype)
{

}

CBulletObject::CBulletObject(CBulletObject&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CBulletObject::~CBulletObject()
{

}

void CBulletObject::SetBulletCollisionProfile(const std::string& Name)
{
	mBody->SetCollisionProfile(Name);
}



BOOL CBulletObject::Init()
{
	if (FALSE == __super::Init())
	{
		return FALSE;
	}

	//mRoot = CreateComponent<CStaticMeshComponent>();
	mRoot = CreateComponent<CSpriteComponent>();
	//mBody = CreateComponent<CColliderAABB2D>();
	mBody = CreateComponent<CColliderOBB2D>();
	mMovement = CreateComponent<CMovementComponent>();

	mRoot->SetTexture("Nuguri", TEXT("Texture/nuguri.png"), 0);
	mRoot->SetTint(0.0f, 1.0f, 0.0f);
	mRoot->SetOpacity(1.0f);
	mRoot->SetWorldScale(0.5f, 0.5f, 1.f);
	mRoot->SetPivot(+0.5f, +0.5f);

	SetRootComponent(mRoot);

	mRoot->AddChild(mBody);
	mBody->SetBoxSize(50.f, 50.f);
	mBody->SetCollisionProfile("PlayerAttack");
	mBody->SetCollisionBeginFunc<CBulletObject>(this, &CBulletObject::CollisionBullet);

	//Movement 셋팅 
	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveAxis(EAxis::Y);
	mMovement->SetMoveSpeed(500.f);

	

	return TRUE;
}

HRESULT CBulletObject::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	//FVector3D Pos = mRoot->GetWorldPosition();

	//mRoot->SetWorldPos(Pos + mRootComponent->GetAxis(EAxis::Y) * mSpeed * DeltaTime);
	//mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y));

	return S_OK;

}

void CBulletObject::CollisionBullet(const FVector3D& HitPoint, CColliderBase* Dest)
{
	//std::cout << "Bullet Hit Collision" << std::endl;

	Dest->GetOwner()->Damage(1.f, this);

	CSpriteEffect* Effect = m_Scene->CreateObj<CSpriteEffect>("HitEffect");

	Effect->SetAnimation("Explosion");
	Effect->SetWorldPos(HitPoint);
	Effect->SetWorldScale(300.f, 300.f);

	Destroy();
}

