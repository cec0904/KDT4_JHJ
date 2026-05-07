#include "pch.h"
#include <Engine/CStateManager.h>

#include "CDragonBasePhase1.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CDragonBasePhase1::CDragonBasePhase1()
	: CSceneObject()
{

}

Client::CDragonBasePhase1::CDragonBasePhase1(const CDragonBasePhase1& Prototype)
	: CSceneObject(Prototype)
{

}

Client::CDragonBasePhase1::CDragonBasePhase1(CDragonBasePhase1&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

Client::CDragonBasePhase1::~CDragonBasePhase1()
{

}

bool CDragonBasePhase1::IsRunAwayFinished()
{
	return mIsRunAwayComplete;
}

void CDragonBasePhase1::TakeDamage(const int& _Damage)
{
	this->mDragonPhase1Hp -= _Damage;

	// HP가 0 또는 음수가 되면,
	if (mDragonPhase1Hp <= 0)
	{
		mDragonPhase1Hp = 0;

		if (mStateManager)
		{
			// 현재 상태가 이미 Death가 아닐 때만 전환
			if (mStateManager->GetCurrentStateName() != "RunAway")
			{
				mStateManager->ChangeState("RunAway");
			}
		}

	}
}

void CDragonBasePhase1::OnDragonPhase1CollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PlayerAttack)
	{
		// 데미지를 1씩 준다잉
		CDragonBasePhase1::TakeDamage(CCupHeadGameDataBase::DataAcess.mShareDamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CPeashooter_EX)
	{
		// 데미지를 1씩 준다잉
		CDragonBasePhase1::TakeDamage(CCupHeadGameDataBase::DataAcess.mPeashooter_EX_DamageValue);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CSpread_EX)
	{
		// 데미지를 1씩 준다잉
		CDragonBasePhase1::TakeDamage(CCupHeadGameDataBase::DataAcess.mSpread_EX_Damage_Value);

		// 빨간색
		mBaseBossRenderPtr->SetTint(1.0f, 0.5f, 0.5f);
		// 투명도 낮춤
		mBaseBossRenderPtr->SetOpacity(0.7f);
	}
}

void CDragonBasePhase1::OnDragonPhase1CollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{

}

void CDragonBasePhase1::OnDragonPhase1CollisionEnd(Engine::CColliderBase* Dest)
{

}

void CDragonBasePhase1::DragonPhase1HP_Binding()
{
	mDragonPhase1Hp = mDragonPhase1HpMax;
}

BOOL CDragonBasePhase1::Init()
{
	CSceneObject::Init();

	mRoot = CreateComponent<Engine::CSceneComponent>();
	mRoot->SetZOrder(Engine::DragonZorder::Dragon);

	mBaseBossRenderPtr = CreateComponent<Engine::CSpriteComponent>();
	mBaseBossRenderPtr->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));

	mColliderBody = CreateComponent<Engine::CColliderOBB2D>();
	mColliderBody->SetBoxSize(100.0f, 600.0f);
	mColliderBody->SetRelativePos(0.0f, 50.0f);

	mRoot->AddChild(mColliderBody);

	mColliderBody->SetZOrder(Engine::DragonZorder::Debug);

	mColliderBody->SetCollisionProfile("DragonDamageBody");

	SetRootComponent(mRoot);

	mRoot->AddChild(mBaseBossRenderPtr);

	mBaseBossRenderPtr->SetAutoSize();
	mBaseBossRenderPtr->SetPivot({ 0.5f, 0.5f });
	mBaseBossRenderPtr->SetZOrder(Engine::DragonZorder::Dragon);

	mAnimation = mBaseBossRenderPtr->CreateAnimation2D<Engine::CAnimation2D>();
	
	{
		mAudio = CreateComponent<Engine::CAudioComponent>();
		mAudio->AddSound("Dragon_Peashot_Fire_01", "dragon_peashot_fire_01");
		mAudio->AddSound("Dragon_Peashot_Fire_02", "dragon_peashot_fire_02");

		mAudio->AddSound("Dragon_Meteor_Start_01", "dragon_meteor_start_01");
		mAudio->AddSound("Dragon_Meteor_Start_02", "dragon_meteor_start_02");
		mAudio->AddSound("Dragon_Meteor_Start_03", "dragon_meteor_start_03");
		mAudio->AddSound("Dragon_Meteor_Start_04", "dragon_meteor_start_04");
	}

	{
		mEyeEffectRender = CreateComponent<Engine::CSpriteComponent>();
		mEyeEffectRender->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
		mEyeEffectRender->SetPivot({ 0.5f, 0.5f });
		mEyeEffectRender->SetAutoSize();

		mRoot->AddChild(mEyeEffectRender);

		mEyeEffectRender->SetZOrder(Engine::FarmZorder::FRONT_EFFECT);

		mEyeEffectAnim = mEyeEffectRender->CreateAnimation2D<Engine::CAnimation2D>();
		
	}


	CDragonBasePhase1::StateManagerBeginPlay();

	CDragonBasePhase1::DragonPhase1HP_Binding();

	{
		mColliderBody->SetCollisionBeginFunc<CDragonBasePhase1>(this, &CDragonBasePhase1::OnDragonPhase1CollisionBegin);
		mColliderBody->SetCollisionOverlapFunc<CDragonBasePhase1>(this, &CDragonBasePhase1::OnDragonPhase1CollisionOverLap);
		mColliderBody->SetCollisionEndFunc<CDragonBasePhase1>(this, &CDragonBasePhase1::OnDragonPhase1CollisionEnd);

	}

	{
		mDamageEffectTimer.TimerInit(CCupHeadGameDataBase::DataAcess.DAMAGE_EFFECT_DURATION);

		//1. 0.2초 간격으로 발사 (원하는 속도로 조절 가능)
		mPeashotFireTimer.TimerInit(0.2f);
	}

	return TRUE;
}

BOOL CDragonBasePhase1::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CDragonBasePhase1::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	mBaseBossRenderPtr->SetOpacity(mOpacity);

	// CoolDownTimer 돌려주고,
	mDamageEffectTimer.UpdateTime(DeltaTime);

	if (mDamageEffectTimer.IsReadyTime())
	{
		mBaseBossRenderPtr->SetTint(1.0f, 1.0f, 1.0f);  // 기본 색상
		mBaseBossRenderPtr->SetOpacity(1.0f);            // 완전 불투명
	}

	return S_OK;
}

HRESULT CDragonBasePhase1::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mStateManager)
	{
		// 여기서 DeltaTime이 전달됨
		mStateManager->Update(DeltaTime);
	}

	return S_OK;
}

HRESULT CDragonBasePhase1::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase1::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase1::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CDragonBasePhase1::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CDragonBasePhase1* CDragonBasePhase1::Clone()
{
	return new CDragonBasePhase1(*this);
}

HRESULT CDragonBasePhase1::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("DragonPhase1");
	ImGui::SliderFloat("Opacity", &mOpacity, 0.0f, 1.0f);
	ImGui::Text("HPMax :  %d", mDragonPhase1HpMax);
	ImGui::Text("HP :  %d", mDragonPhase1Hp);
	ImGui::End();
#endif // _DEBUG

	return S_OK;
}












