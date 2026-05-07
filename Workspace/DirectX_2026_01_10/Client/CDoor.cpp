#include "pch.h"
#include "CDoor.h"

#include <Engine/CInput.h>

#include "COverWorldLevel.h"
#include "CSceneManager.h"

#include "CCupHead.h"

Client::CDoor::CDoor()
	:CSceneObject()
{

}

Client::CDoor::CDoor(const CDoor& Prototype)
	:CSceneObject(Prototype)
{

}

Client::CDoor::CDoor(CDoor&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

Client::CDoor::~CDoor()
{

}

BOOL Client::CDoor::Init()
{
	CSceneObject::Init();

	//SCENE_KET_MGR->AddBindKey("MoveOverWorld", 'Z');

	mRootRenderPtr = CreateComponent<Engine::CSceneComponent>();
	mRootRenderPtr->SetPivot(0.5f, 0.5f);

	mSpriteRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mSpriteRenderPtr->SetTexture("Tex_Tutorial_ZButton", TEXT("Texture\\Level\\Overworld\\overworld_zbutton.png"), 0);
	mSpriteRenderPtr->SetPivot(0.5f, 0.5f);
	mSpriteRenderPtr->SetWorldScale(50.0f, 50.0f);
	mSpriteRenderPtr->SetTint(1.0f, 1.0f, 1.0f);
	mSpriteRenderPtr->SetZOrder(Engine::Z_Order::UI);


	SetRootComponent(mRootRenderPtr);

	mColliderBodyRenderPtr = CreateComponent<Engine::CColliderAABB2D>();
	mColliderBodyRenderPtr->SetBoxSize(150.0f, 100.0f);
	mColliderBodyRenderPtr->SetPivot(0.5f, 0.5f);

	

	mColliderBodyRenderPtr->SetZOrder(Engine::Z_Order::Collider);
	mColliderBodyRenderPtr->SetCollisionProfile("SceneChangeCollider");

	mColliderBodyRenderPtr->SetCollisionBeginFunc<CDoor>(this, &CDoor::CollisionCDoorBegin);
	mColliderBodyRenderPtr->SetCollisionOverlapFunc<CDoor>(this, &CDoor::CollisionCDoorOverlap);
	mColliderBodyRenderPtr->SetCollisionEndFunc<CDoor>(this, &CDoor::CollisionCDoorEnd);

	mRootRenderPtr->AddChild(mColliderBodyRenderPtr);
	mRootRenderPtr->AddChild(mSpriteRenderPtr);
	mSpriteRenderPtr->SetRelativePos(0.0f, 280.0f);
	mSpriteRenderPtr->SetEnable(false);

	return TRUE;
}

BOOL Client::CDoor::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT Client::CDoor::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CDoor::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}


HRESULT Client::CDoor::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CDoor::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}


HRESULT Client::CDoor::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT Client::CDoor::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT Client::CDoor::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CDoor* Client::CDoor::Clone()
{
	return new CDoor(*this);
}



HRESULT Client::CDoor::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void Client::CDoor::CollisionCDoorBegin(const FVector3D& HitPoint, class CColliderBase* Dest)
{
	// 플레이어와 충돌 시작 시
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		CCupHead* pCCupHead = dynamic_cast<CCupHead*>(Dest->GetOwner());
		if (pCCupHead)
		{
			mSpriteRenderPtr->SetEnable(true);
			// 상호작용 가능 상태로 변경
			pCCupHead->SetDoorInteractable(true);
		}
	}
}

void Client::CDoor::CollisionCDoorOverlap(const FVector3D& HitPoint, class CColliderBase* Dest)
{
	
}

void Client::CDoor::CollisionCDoorEnd(class CColliderBase* Dest)
{
	// 플레이어와 충돌 종료 시
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		CCupHead* pCCupHead = dynamic_cast<CCupHead*>(Dest->GetOwner());
		if (pCCupHead)
		{
			mSpriteRenderPtr->SetEnable(false);
			// 상호작용 불가능 상태로 변경
			pCCupHead->SetDoorInteractable(false);
		}
	}
}








