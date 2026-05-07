#include "pch.h"
#include <Engine/CScene.h>

#include "CCupHead.h"
#include "CFireWorkC.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CFireWorkC::CFireWorkC()
{

}

CFireWorkC::~CFireWorkC()
{

}

BOOL CFireWorkC::Init()
{
	CSceneObject::Init();
	mRenderer = CreateComponent<CSpriteComponent>();
	SetRootComponent(mRenderer);
	mRenderer->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mRenderer->SetAutoSize();
	mRenderer->SetPivot({ 0.5f, 0.5f });
	mRenderer->SetZOrder(Engine::DragonZorder::FireWork);

	mAnimation = mRenderer->CreateAnimation2D<CAnimation2D>();

	// 애니메이션 시퀀스 등록
	mAnimation->AddSequence("FireWork_C_Move", 1.0f, 1.0f, true, false);

	mAnimation->AddSequence("FireWork_Jump_Intro", 0.5f, 1.0f, false, false);

	mAnimation->AddSequence("FireWork_Jump_Inter", 0.2f, 1.0f, false, false);

	mAnimation->AddSequence("FireWork_Jump_Loop", 0.5f, 1.0f, true, false);

	mAnimation->ChangeAnimation("FireWork_C_Move");


	mCollider = CreateComponent<CColliderSphere2D>();
	mCollider->SetRadius(50.0f);
	mCollider->SetCollisionProfile("FireWorkAttker");

	mCollider->SetZOrder(Engine::DragonZorder::Debug);

	mCollider->SetCollisionBeginFunc(this, &CFireWorkC::OnCollisionBegin);

	mRenderer->AddChild(mCollider);

	mJumpWaitTimer.TimerInit(Engine::CGameEngineRandom::MainRandom.RandomFloat(0.5f, 2.0f));

	// 초기 상태 설정
	mState = EState::Move;

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();

		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_01", "dragon_fire_marcher_B_crouch_start_01");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_02", "dragon_fire_marcher_B_crouch_start_02");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_03", "dragon_fire_marcher_B_crouch_start_03");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_04", "dragon_fire_marcher_B_crouch_start_04");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_05", "dragon_fire_marcher_B_crouch_start_05");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_06", "dragon_fire_marcher_B_crouch_start_06");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_07", "dragon_fire_marcher_B_crouch_start_07");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_08", "dragon_fire_marcher_B_crouch_start_08");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_09", "dragon_fire_marcher_B_crouch_start_09");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Crouch_Start_10", "dragon_fire_marcher_B_crouch_start_10");

		mAudio->AddSound("Dragon_Fire_Marcher_B_Jump_Start_01", "dragon_fire_marcher_B_jump_start_01");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Jump_Start_02", "dragon_fire_marcher_B_jump_start_02");
		mAudio->AddSound("Dragon_Fire_Marcher_B_Jump_Start_03", "dragon_fire_marcher_B_jump_start_03");
	}

	return TRUE;
}

HRESULT CFireWorkC::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	CFireWorkC::Update_FireWork_C_State(DeltaTime);

	

	return S_OK;
}

void CFireWorkC::JumpToPlayer()
{
	// 플레이어 위치 찾기
	CSceneObject* pPlayer = m_Scene->FindObjectFromType<Client::CCupHead>();

	Engine::FVector3D TargetPos;
	if (pPlayer)
	{
		TargetPos = pPlayer->GetWorldPosition();
	}
	else
	{
		// 플레이어가 없으면 현재 위치 기준 약간 앞쪽으로 설정
		TargetPos = GetWorldPosition() + FVector3D(-200.0f, 0.0f, 0.0f);
	}

	Engine::FVector3D StartPos = GetWorldPosition();

	// X축 거리와 방향 계산
	float DistX = TargetPos.x - StartPos.x;

	// 체공 시간 설정 
	float AirTime = CCupHeadGameDataBase::DataAcess.FIREWORK_AIR_TIME;

	// 수평 속도: 거리 / 시간
	float VelX = DistX / AirTime;

	float JumpPower = CCupHeadGameDataBase::DataAcess.FIREWORK_JUMP_POWER;

	mVelocity = { VelX, JumpPower, 0.0f };
}

void CFireWorkC::Update_FireWork_C_State(float DeltaTime)
{
	switch (mState)
	{
	case EState::Move:
	{
		// 이동 상태: 앞으로 전진
		AddWorldPos(FVector3D::Right * CCupHeadGameDataBase::DataAcess.FIREWORK_SPEED * DeltaTime);

		mJumpWaitTimer.UpdateTime(DeltaTime);

		if (mJumpWaitTimer.IsReadyTime())
		{
			// (이동 멈춤)
			// 타이머가 되면 JumpIntro 상태로 전환 
			mState = EState::JumpIntro;
			mAnimation->ChangeAnimation("FireWork_Jump_Intro");
			CFireWorkC::FireWork_JumpIntro_SoundOn(true);
		}
		break;
	}
	case EState::JumpIntro:
	{
		

		if (mAnimation->IsAnimationEnd())
		{
			mState = EState::JumpInter;
			mAnimation->ChangeAnimation("FireWork_Jump_Inter");
			JumpToPlayer();
		}
		break;
	}
	case EState::JumpInter:
	{
		mVelocity.y -= mGravity * DeltaTime;
		AddWorldPos(mVelocity * DeltaTime);

		if (mAnimation->IsAnimationEnd())
		{
			// Inter가 끝나면 Jump_Loop로 전환
			mState = EState::JumpLoop;
			mAnimation->ChangeAnimation("FireWork_Jump_Loop");
			CFireWorkC::FireWork_JumpLoop_SoundOn(true);
		}
		break;
	}
	case EState::JumpLoop:
	{
		mVelocity.y -= mGravity * DeltaTime;
		AddWorldPos(mVelocity * DeltaTime);
		break;
	}
	}

	// 화면 밖으로 나가면 제거 (Y축 아래로 떨어지거나 X축 밖으로 나감)
	if (GetWorldPosition().y < -600.0f || GetWorldPosition().x < -1200.0f)
	{
		Destroy();
	}
}

void CFireWorkC::FireWork_JumpIntro_SoundOn(const bool& SoundOn)
{
	if (SoundOn)
	{
		const int RandomIndex = CGameEngineRandom::MainRandom.RandomInt(1, 10);
		switch (RandomIndex)
		{
		case 1:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_01");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_01");

			break;
		}
		case 2:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_02");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_02");

			break;
		}
		case 3:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_03");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_03");

			break;
		}
		case 4:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_04");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_04");

			break;
		}
		case 5:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_05");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_05");
			break;
		}
		case 6:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_06");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_06");

			break;
		}
		case 7:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_07");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_07");

			break;
		}
		case 8:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_08");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_08");

			break;
		}
		case 9:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_09");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_09");

			break;
		}
		case 10:
		{
			//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_crouch_start_10");
			mAudio->Play("Dragon_Fire_Marcher_B_Crouch_Start_10");

			break;
		}
		default:
			break;
		}
	}
}

void CFireWorkC::FireWork_JumpLoop_SoundOn(const bool& SoundOn)
{
	const int RnadomIndex = CGameEngineRandom::MainRandom.RandomInt(1, 3);

	if (RnadomIndex == 1)
	{
		//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_jump_start_01");
		mAudio->Play("Dragon_Fire_Marcher_B_Jump_Start_01");
	}
	else if (RnadomIndex == 2)
	{
		//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_jump_start_02");
		mAudio->Play("Dragon_Fire_Marcher_B_Jump_Start_02");

	}
	else
	{
		//ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_fire_marcher_B_jump_start_03");
		mAudio->Play("Dragon_Fire_Marcher_B_Jump_Start_03");

	}
}

void CFireWorkC::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 피격 로직
}