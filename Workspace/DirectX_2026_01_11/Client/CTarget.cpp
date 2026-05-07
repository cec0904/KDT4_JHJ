#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CTexture.h>


#include "CTargetExplosion.h"
#include "CTarget.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTarget::CTarget()
	:CSceneObject()
{
}

CTarget::CTarget(const CTarget& Prototype)
	:CSceneObject(Prototype)
{
}

CTarget::CTarget(CTarget&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CTarget::~CTarget()
{

}

BOOL CTarget::Init()
{
	__super::Init();

	this->mStandSpriteRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	this->mStandSpriteRenderPtr->SetTexture("Tex_tutorial_pyramid_topper");
	this->mStandSpriteRenderPtr->SetZOrder(Engine::Z_Order::Object);
	this->mStandSpriteRenderPtr->SetTint(1.0f, 1.0f, 1.0f);
	this->mStandSpriteRenderPtr->SetOpacity(1.0f);
	this->mStandSpriteRenderPtr->SetPivot(0.5f, 0.5f);

	this->mTargetSpriteRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	this->mTargetSpriteRenderPtr->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);
	this->mTargetSpriteRenderPtr->SetZOrder(Engine::Z_Order::Object);
	this->mTargetSpriteRenderPtr->SetTint(1.0f, 1.0f, 1.0f);
	this->mTargetSpriteRenderPtr->SetOpacity(1.0f);
	this->mTargetSpriteRenderPtr->SetPivot(0.5f, 0.5f);

	


	// 텍스처의 너비, 높이를 가져온다.(Body)
	{
		CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_tutorial_pyramid_topper");
		if (pTexture)
		{
			const FTextureInfo* texInfo = pTexture->GetTexture(0);
			fStandfWidth = static_cast<FLOAT>(texInfo->Width - 28.f);
			fStandHeight = static_cast<FLOAT>(texInfo->Height);
			this->mStandSpriteRenderPtr->SetWorldScale(fStandfWidth, fStandHeight, 0.0f);
		}
	}

	// 텍스처의 너비, 높이를 가져온다.(Body)
	{
		CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_tutorial_target");
		if (pTexture)
		{
			const FTextureInfo* texInfo = pTexture->GetTexture(0);
			fTargetfWidth = static_cast<FLOAT>(texInfo->Width);
			fTargetfHeight = static_cast<FLOAT>(texInfo->Height);

		}
	}

	// 타겟 애니메이션 추가
	{
		mAnimation = mTargetSpriteRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
		mAnimation->AddSequence("TUTORIAL_TARGET", 1.0f, 1.0f, true, false);
	}

	// Target-Destroy Sound
	{
		mAudio = CreateComponent<Engine::CAudioComponent>();
		mAudio->AddSound("Target_Destroy", "explosion_boss_death_0001", false);
	}


	this->mStandBodyRenderPtr = CreateComponent<Engine::CColliderOBB2D>();
	this->mStandBodyRenderPtr->SetBoxSize(fStandfWidth - 60.f, fStandHeight - 78.f);
	this->mStandBodyRenderPtr->SetZOrder(Engine::Z_Order::Collider);

	this->SetRootComponent(mStandSpriteRenderPtr);
	this->mStandSpriteRenderPtr->AddChild(mStandBodyRenderPtr);
	this->mStandSpriteRenderPtr->AddChild(mTargetSpriteRenderPtr);

	{
		this->mTargetSpriteRenderPtr->SetRelativeScale(0.5f, 0.5f, 0.0f);
		this->mTargetSpriteRenderPtr->SetRelativePos(0.0f, 118.f);
		this->mTargetSpriteRenderPtr->SetZOrder(Engine::Z_Order::Target);
	}

	

	this->mTargetBodyRenderPtr = CreateComponent<Engine::CColliderOBB2D>();
	this->mTargetBodyRenderPtr->SetBoxSize(fTargetfWidth + 20.f, fTargetfHeight);
	this->mTargetSpriteRenderPtr->AddChild(mTargetBodyRenderPtr);
	this->mTargetBodyRenderPtr->SetZOrder(Engine::Z_Order::Collider);

	{
		mTargetBodyRenderPtr->SetCollisionBeginFunc<CTarget>(this, &CTarget::CollisionCTargetBegin);
		mTargetBodyRenderPtr->SetCollisionOverlapFunc<CTarget>(this, &CTarget::CollisionCTargetOverLap);
		mTargetBodyRenderPtr->SetCollisionEndFunc<CTarget>(this, &CTarget::CollisionCTargetEnd);

		mTargetBodyRenderPtr->SetCollisionProfile("STATIC_OBJECT");
		mStandBodyRenderPtr->SetCollisionProfile("STATIC_OBJECT");
	}

	mColorTime.TimerInit(0.2f);

	return TRUE;
}

BOOL CTarget::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CTarget::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	mColorTime.UpdateTime(DeltaTime);

	return S_OK;
}

HRESULT CTarget::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	

	if (mColorTime.IsReadyTime() == true)
	{
		this->mTargetSpriteRenderPtr->SetTint(1.0f, 1.0f, 1.0f);
	}

	return S_OK;
}

HRESULT CTarget::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CTarget::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CTarget::CollisionCTargetBegin(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		this->mTargetSpriteRenderPtr->SetTint(0.5f, 0.5f, 0.5f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		this->mTargetSpriteRenderPtr->SetTint(0.5f, 0.5f, 0.5f);
	}
}

void CTarget::CollisionCTargetOverLap(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		this->mTargetSpriteRenderPtr->SetTint(0.5f, 0.5f, 0.5f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		this->mTargetSpriteRenderPtr->SetTint(0.5f, 0.5f, 0.5f);
	}
}

void CTarget::CollisionCTargetEnd(CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{		
		this->SetMinusHp(CCupHeadGameDataBase::DataAcess.mShareDamageValue);
		
		
		if (this->mHp <= 0)
		{
			CTarget::CreateBossExplosion();
			CTarget::DeathSoundOn(true);
			this->Destroy();
		}
		
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		this->SetMinusHp(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		if (this->mHp <= 0)
		{
			CTarget::CreateBossExplosion();
			CTarget::DeathSoundOn(true);
			this->Destroy();
		}
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		this->SetMinusHp(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		if (this->mHp <= 0)
		{
			CTarget::CreateBossExplosion();
			CTarget::DeathSoundOn(true);
			this->Destroy();
		}
	}
}

void CTarget::CreateBossExplosion()
{
	// 타겟 폭팔 이펙트 생성
	CTargetExplosion* pTargetExplosion = m_Scene->CreateObj<CTargetExplosion>("TargetExplosion");
	pTargetExplosion->SetZOrder(Engine::Z_Order::Effect);

	// 위치 설정
	FVector3D TargetPos = mStandSpriteRenderPtr->GetWorldPosition();
	TargetPos.y -= mStandBodyRenderPtr->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	pTargetExplosion->SetWorldPos(TargetPos);
	pTargetExplosion->SetWorldScale(680.0f, 780.f);
}

void CTarget::DeathSoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		mAudio->Play("Target_Destroy");
	}
	else
	{
		mAudio->Stop("Target_Destroy");
	}
}

