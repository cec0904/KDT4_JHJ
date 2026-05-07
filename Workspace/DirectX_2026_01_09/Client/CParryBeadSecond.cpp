#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CTexture.h>

#include "CParryBeadSecond.h"
#include "CCupHead.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CParryBeadSecond::CParryBeadSecond()
	:CParryBase()
{
	m_BeadId = ParryBead::Second_Bead;
}

CParryBeadSecond::CParryBeadSecond(const CParryBeadSecond& Prototype)
	:CParryBase(Prototype)
{
	m_BeadId = ParryBead::Second_Bead;
}

CParryBeadSecond::CParryBeadSecond(CParryBeadSecond&& Prototype) noexcept
	:CParryBase(Prototype)
{
	m_BeadId = ParryBead::Second_Bead;
}

CParryBeadSecond::~CParryBeadSecond()
{

}

BOOL CParryBeadSecond::Init()
{
	__super::Init();

	mParryLightBeadSpriteRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mParryBodyRenderPtr = CreateComponent<Engine::CColliderOBB2D>();

	m_Scene->GetAssetManager()->LoadTexture("SecondParryBeadOn", TEXT("Texture\\Level\\TutorialLevel\\tutorial_pink_sphere_2.png"));
	m_Scene->GetAssetManager()->LoadTexture("SecondParryBeadOff", TEXT("Texture\\Level\\TutorialLevel\\tutorial_sphere_2.png"));

	mParryLightBeadSpriteRenderPtr->SetTexture("SecondParryBeadOff", 0);

	this->mParryLightBeadSpriteRenderPtr->SetTint(1.0f, 1.0f, 1.0f);
	this->mParryLightBeadSpriteRenderPtr->SetOpacity(1.0f);
	this->mParryLightBeadSpriteRenderPtr->SetPivot(0.5f, 0.5f);

	this->mParryLightBeadSpriteRenderPtr->SetWorldScale(55.0f, 55.0f, 0.0f);
	// Z-Order
	this->mParryLightBeadSpriteRenderPtr->SetZOrder(Engine::Z_Order::Object);

	// 루트 컴포넌트 만들어주고
	SetRootComponent(this->mParryLightBeadSpriteRenderPtr);

	// 삽입
	this->mParryLightBeadSpriteRenderPtr->AddChild(this->mParryBodyRenderPtr);
	this->mParryBodyRenderPtr->SetBoxSize(55.f, 55.f);

	// Z-Order
	this->mParryBodyRenderPtr->SetZOrder(Engine::Z_Order::Collider);

	this->mParryBodyRenderPtr->SetCollisionProfile("ParryBead");

	mParryBodyRenderPtr->SetCollisionOverlapFunc<CParryBeadSecond>(this, &CParryBeadSecond::CollisionCParryBeadOverLap);

	return TRUE;
}

BOOL CParryBeadSecond::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CParryBeadSecond::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	if (GetCurrentActiveBead() == m_BeadId)
	{
		mParryLightBeadSpriteRenderPtr->SetTexture("SecondParryBeadOn");
		mParryBodyRenderPtr->SetCollisionProfile("ParryBead"); // 활성화 시 충돌 활성화
		this->mParryLightBeadSpriteRenderPtr->SetWorldScale(81.0f, 76.0f, 0.0f);
		this->mParryBodyRenderPtr->SetBoxSize(81.0f, 76.0f);
		mParryBodyRenderPtr->SetEnable(true);
	}
	else
	{
		mParryLightBeadSpriteRenderPtr->SetTexture("SecondParryBeadOff");
		mParryBodyRenderPtr->SetCollisionProfile("ParryBead"); // 비활성화 시 충돌 무시
		this->mParryLightBeadSpriteRenderPtr->SetWorldScale(55.0f, 55.0f, 0.0f);
		this->mParryBodyRenderPtr->SetBoxSize(55.0f, 55.0f);
		mParryBodyRenderPtr->SetEnable(false);
	}


	return S_OK;
}

HRESULT CParryBeadSecond::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	



	return S_OK;
}

HRESULT CParryBeadSecond::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CParryBeadSecond::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CParryBeadSecond::CollisionCParryBeadBegin(const FVector3D& HitPoint, CColliderBase* Dest)
{
	
}

void CParryBeadSecond::CollisionCParryBeadOverLap(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Player)
	{
		CCupHead* pDynamic_CupHead_Ptr = dynamic_cast<CCupHead*>(Dest->GetOwner());
		if (!pDynamic_CupHead_Ptr)
		{
			ERR_MSG_BOX("NULL");
			return;
		}

		// 현재 구슬이 활성화 상태이고, 플레이어가 패리 중일 때
		if (GetCurrentActiveBead() == m_BeadId && pDynamic_CupHead_Ptr->GetIsParry() == true)
		{
			UpdateBead(); // 다음 구슬 활성화
		}
	}
}

void CParryBeadSecond::CollisionCParryBeadEnd(CColliderBase* Dest)
{

}

