#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CStateManager.h>
#include "CContentObjectSpawnPoint.h"

#include "CMeteo.h"
#include "CDragonPeashotParryProjectile.h"
#include "CDragonPeashotProjectile.h"
#include "CCupHead.h"
#include "CDragonBasePhase1.h"

void CDragonBasePhase1::StateManagerBeginPlay()
{
	{
		mAnimation->AddSequence("dragon1_intro", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("dragon1_idle", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Attack_Intro", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Attack_Intro_Loop", 0.7f, 1.0f, true, false);
		mAnimation->AddSequence("MeteorAttack_Shoot_Front", 0.5f, 1.0f, true, false);
		mAnimation->AddSequence("Dragon_MeteorAttack_Shoot_Front_LollBack", 0.5f, 1.0f, true, false);
		mAnimation->AddSequence("Dragon_MeteorAttack_Outro", 0.5f, 1.0f, true, false);

		mAnimation->AddSequence("Dragon_PeashotAttack_Intro", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Dragon_PeashotAttack_Shoot", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Dragon_PeashotAttack_Outro", 1.0f, 1.0f, true, false);
	}



	mStateManager = std::make_unique<Engine::CStateManager>();

	mStateManager->CreateState("Intro")
		->SetEnter(std::bind(&CDragonBasePhase1::OnIntroEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnIntroUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnIntroExit, this));

	mStateManager->CreateState("Idle")
		->SetEnter(std::bind(&CDragonBasePhase1::OnIdleEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnIdleUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnIdleExit, this));

	// 1. 공격 시작 (준비)
	mStateManager->CreateState("AttackIntro")
		->SetEnter(std::bind(&CDragonBasePhase1::OnAttackIntroEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnAttackIntroUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnAttackIntroExit, this));

	// 2. 공격 대기 (숨 들이마시기)
	mStateManager->CreateState("AttackLoop")
		->SetEnter(std::bind(&CDragonBasePhase1::OnAttackLoopEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnAttackLoopUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnAttackLoopExit, this));

	// 3. 발사 (Shoot) - 여기서 분기 발생!
	mStateManager->CreateState("AttackShoot")
		->SetEnter(std::bind(&CDragonBasePhase1::OnAttackShootEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnAttackShootUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnAttackShootExit, this));

	// 4. 재장전 (LollBack) - 다시 Loop로 돌아감
	mStateManager->CreateState("AttackLollBack")
		->SetEnter(std::bind(&CDragonBasePhase1::OnAttackLollBackEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnAttackLollBackUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnAttackLollBackExit, this));

	// 5. 종료 (Outro) - Idle로 돌아감
	mStateManager->CreateState("AttackOutro")
		->SetEnter(std::bind(&CDragonBasePhase1::OnAttackOutroEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnAttackOutroUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnAttackOutroExit, this));


	// 6. 빔 공격 인트로 (Intro) - Idle로 돌아감
	mStateManager->CreateState("AttackPeashotIntro")
		->SetEnter(std::bind(&CDragonBasePhase1::OnPeashotAttackIntroEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnPeashotAttackIntroUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnPeashotAttackIntroExit, this));


	mStateManager->CreateState("AttackPeashotShoot")
		->SetEnter(std::bind(&CDragonBasePhase1::OnPeashotAttackShootEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnPeashotAttackShootUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnPeashotAttackShootExit, this));

	mStateManager->CreateState("AttackPeashotOutro")
		->SetEnter(std::bind(&CDragonBasePhase1::OnPeashotAttackOutroEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnPeashotAttackOutroUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnPeashotAttackOutroExit, this));

	mStateManager->CreateState("RunAway")
		->SetEnter(std::bind(&CDragonBasePhase1::OnRunAwayEnter, this))
		->SetUpdate(std::bind(&CDragonBasePhase1::OnRunAwayUpdate, this, std::placeholders::_1))
		->SetExit(std::bind(&CDragonBasePhase1::OnRunAwayExit, this));


	// ✅ Notify는 Shoot 애니메이션에만 걸어줍니다.
	mAnimation->AddNotify("MeteorAttack_Shoot_Front", 7, this, &CDragonBasePhase1::OnMeteoShootNotify);
	// Peashot 공격용 Notify 추가 (예: 8프레임에 총알 발사, 프레임 번호는 애니메이션에 맞게 조정)
	mAnimation->AddNotify("Dragon_PeashotAttack_Shoot", 8, this, &CDragonBasePhase1::OnPeashotShootNotify);

	mStateManager->ChangeState("Intro");
}

void CDragonBasePhase1::OnIntroEnter()
{
	mAnimation->ChangeAnimation("dragon1_intro");
}

void CDragonBasePhase1::OnIntroUpdate(const FLOAT DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("dragon1_intro"))
	{
		mStateManager->ChangeState("Idle");
	}
}

void CDragonBasePhase1::OnIntroExit()
{

}


void CDragonBasePhase1::OnIdleEnter()
{
	mAnimation->ChangeAnimation("dragon1_idle");
}

void CDragonBasePhase1::OnIdleUpdate(const FLOAT DeltaTime)
{
	static float attackTimer = 0.0f;
	attackTimer += DeltaTime;

	if (attackTimer >= 3.0f) // 3초마다 공격
	{
		attackTimer = 0.0f;
		int randomAttack = Engine::CGameEngineRandom::MainRandom.RandomInt(0, 1);

		if (0 == randomAttack)
		{
			mStateManager->ChangeState("AttackIntro");
		}
		else if (1 == randomAttack)
		{
			mStateManager->ChangeState("AttackPeashotIntro");
		}
	}
}

void CDragonBasePhase1::OnIdleExit()
{

}

void CDragonBasePhase1::OnAttackIntroEnter()
{
	mAnimation->ChangeAnimation("Attack_Intro");
	mMeteorCount = 0; // ✅ 공격 시작할 때 카운트 초기화
}

void CDragonBasePhase1::OnAttackIntroUpdate(const FLOAT DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("Attack_Intro"))
	{
		mStateManager->ChangeState("AttackLoop");
	}
}

void CDragonBasePhase1::OnAttackIntroExit()
{

}

void CDragonBasePhase1::OnAttackLoopEnter()
{
	mAnimation->ChangeAnimation("Attack_Intro_Loop");
}

void CDragonBasePhase1::OnAttackLoopUpdate(const FLOAT DeltaTime)
{
	// 루프 애니메이션이 한 번 끝나면 바로 발사 상태로 전환
	// (원한다면 여기서 랜덤하게 시간을 끌 수도 있습니다)
	if (mAnimation->IsAnimationJustFinished("Attack_Intro_Loop"))
	{
		mStateManager->ChangeState("AttackShoot");
	}
}

void CDragonBasePhase1::OnAttackLoopExit()
{

}

void CDragonBasePhase1::OnAttackShootEnter()
{
	mAnimation->ChangeAnimation("MeteorAttack_Shoot_Front");
	// 이 애니메이션의 7프레임에 Notify가 있어서 CreateMeteo()가 호출됨
}

void CDragonBasePhase1::OnAttackShootUpdate(const FLOAT DeltaTime)
{
	// 발사 애니메이션이 끝났을 때 판단
	if (mAnimation->IsAnimationJustFinished("MeteorAttack_Shoot_Front"))
	{
		mMeteorCount++; // 발사 횟수 증가

		// ✅ 아직 덜 쐈으면 -> LollBack (재장전)
		if (mMeteorCount < mMaxMeteorCount)
		{
			mStateManager->ChangeState("AttackLollBack");
		}
		// ✅ 다 쐈으면 -> Outro (종료)
		else
		{
			mStateManager->ChangeState("AttackOutro");
		}
	}
}

void CDragonBasePhase1::OnAttackShootExit()
{

}

void CDragonBasePhase1::OnAttackLollBackEnter()
{
	mAnimation->ChangeAnimation("Dragon_MeteorAttack_Shoot_Front_LollBack");
}

void CDragonBasePhase1::OnAttackLollBackUpdate(const FLOAT DeltaTime)
{
	// 재장전 모션이 끝나면 다시 숨 들이마시기(Loop)로 이동
	if (mAnimation->IsAnimationJustFinished("Dragon_MeteorAttack_Shoot_Front_LollBack"))
	{
		mStateManager->ChangeState("AttackLoop");
	}
}

void CDragonBasePhase1::OnAttackLollBackExit()
{

}

void CDragonBasePhase1::OnAttackOutroEnter()
{
	mAnimation->ChangeAnimation("Dragon_MeteorAttack_Outro");
}

void CDragonBasePhase1::OnAttackOutroUpdate(const FLOAT DeltaTime)
{
	// 종료 모션이 끝나면 Idle 상태로 복귀
	if (mAnimation->IsAnimationJustFinished("Dragon_MeteorAttack_Outro"))
	{
		mStateManager->ChangeState("Idle");
	}
}

void CDragonBasePhase1::OnAttackOutroExit()
{

}

void CDragonBasePhase1::OnMeteoShootNotify()
{
	CDragonBasePhase1::CreateMeteo();
}

void CDragonBasePhase1::OnPeashotAttackIntroEnter()
{
	ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_peashot_in");
	mAnimation->ChangeAnimation("Dragon_PeashotAttack_Intro");
}

void CDragonBasePhase1::OnPeashotAttackIntroUpdate(const FLOAT DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("Dragon_PeashotAttack_Intro"))
	{
		mStateManager->ChangeState("AttackPeashotShoot");
	}
}

void CDragonBasePhase1::OnPeashotAttackIntroExit()
{

}

void CDragonBasePhase1::OnPeashotAttackShootEnter()
{
	mAnimation->ChangeAnimation("Dragon_PeashotAttack_Shoot");

	// 1. 공격 시작 시 카운트 초기화
	mPeashotBurstCount = 0;

	// 2. 공유 플래그를 새로 생성
	mSharedBeamHitFlag = std::make_shared<bool>(false);

	// 3. 공격 시작 시점에 플레이어 방향을 계산하여 고정!
	Engine::FVector3D dragonPos = GetWorldPosition();
	Engine::FVector3D startPos = dragonPos + Engine::FVector3D(-150.0f, 280.0f, 0.0f);

	// 기본 왼쪽
	m_FixedAttackDir = Engine::FVector3D(-1.0f, 0.0f, 0.0f);

	Client::CCupHead* pPlayer = m_Scene->FindObjectFromType<Client::CCupHead>();
	if (pPlayer)
	{
		// 플레이어의 위치 (약간 위쪽을 조준하도록 보정)
		Engine::FVector3D targetPos = pPlayer->GetWorldPosition() + Engine::FVector3D(0.0f, 50.0f, 0.0f);

		// 방향 계산 후 멤버 변수에 저장 (이후 3발은 이 방향을 계속 사용)
		m_FixedAttackDir = Engine::CGameEngineMath::TargetTowards2D(
			Engine::FVector3D::Zero,
			startPos,
			targetPos
		);
	}
}

void CDragonBasePhase1::OnPeashotAttackShootUpdate(const FLOAT DeltaTime)
{
	// ✅ 타이머 업데이트
	mPeashotFireTimer.UpdateTime(DeltaTime);

	// ✅ 3발(0, 1, 2) 쏠 때까지 반복
	if (mPeashotBurstCount < 3)
	{
		if (mPeashotFireTimer.IsReadyTime())
		{
			CreatePeashotBullet();
		}
	}

	if (mAnimation->IsAnimationJustFinished("Dragon_PeashotAttack_Shoot"))
	{
		mStateManager->ChangeState("AttackPeashotOutro");
	}
}

void CDragonBasePhase1::OnPeashotAttackShootExit()
{

}

void CDragonBasePhase1::OnPeashotAttackOutroEnter()
{
	mAnimation->ChangeAnimation("Dragon_PeashotAttack_Outro");
}

void CDragonBasePhase1::OnPeashotAttackOutroUpdate(const FLOAT DeltaTime)
{
	if (mAnimation->IsAnimationJustFinished("Dragon_PeashotAttack_Outro"))
	{
		mStateManager->ChangeState("Idle");
	}
}

void CDragonBasePhase1::OnPeashotAttackOutroExit()
{

}

void CDragonBasePhase1::OnRunAwayEnter()
{
	mAnimation->ChangeAnimation("dragon1_idle");

	if (mColliderBody)
	{
		mColliderBody->SetEnable(false);
	}

	ClearMeteors();
	ClearPeashots();

	if (mBaseBossRenderPtr)
	{
		mBaseBossRenderPtr->SetTint(1.0f, 1.0f, 1.0f);
		mBaseBossRenderPtr->SetOpacity(1.0f);
	}

	CCupHeadGameDataBase::DataAcess.bCDragonPhase1Clear = true;

}

void CDragonBasePhase1::OnRunAwayUpdate(const FLOAT DeltaTime)
{
	this->AddWorldPos(Engine::FVector3D::Right * 300.0f * DeltaTime);

	if (GetWorldPosition().x > 1000.0f)
	{
		//Destroy();
		// 만약 여기서 페이즈 2를 시작해야 한다면, 
		// CDragonLevel 씬에 알리거나 이벤트를 발생시켜야 합니다.

		mIsRunAwayComplete = true;
	}

}

void CDragonBasePhase1::OnRunAwayExit()
{
	
}

void CDragonBasePhase1::OnPeashotShootNotify()
{
	// CDragonBasePhase1::CreatePeashotBullet();
}

//void CDragonBasePhase1::CreateMeteo()
//{
//	// 씬에서 CMeteo 생성
//	CMeteo* meteor = m_Scene->CreateObj<CMeteo>("Meteor");
//	meteor->SetName("Meteor");
//	meteor->SetZOrder(Engine::DragonZorder::Meteo);
//
//	if (meteor)
//	{
//		Engine::FVector3D dragonPos = GetWorldPosition();
//		Engine::FVector3D startPos = dragonPos + Engine::FVector3D(-250.0f, 120.0f, 0.0f);
//		meteor->SetWorldPos(startPos);
//
//		meteor->SetMeteoSpeed(600.0f);      // 더 빠르게 왼쪽으로 이동
//		meteor->SetWaveFrequency(3.0f);     // 더 빠르게 꿀렁거림
//		meteor->SetWaveAmplitude(400.0f);   // 위아래 폭은 좀 좁게
//	}
//}

void CDragonBasePhase1::CreateMeteo()
{
	// 1. 생성 위치 계산
	Engine::FVector3D dragonPos = GetWorldPosition();
	Engine::FVector3D startPos = dragonPos + Engine::FVector3D(-250.0f, 120.0f, 0.0f);

	// 2. SpawnPoint를 통해 생성하고, 결과를 받아옴
	auto meteor = Client::CContentObjectSpawnPoint::SpawnMeteor(m_Scene, startPos);

	int a = 0;

	// 3. 벡터에 보관 (나중에 지우기 위해)
	if (meteor)
	{
		const int RandomIndex = CGameEngineRandom::MainRandom.RandomInt(0, 3);

		if (0 == RandomIndex)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_meteor_start_01");
		}
		else if (1 == RandomIndex)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_meteor_start_02");
		}
		else if (2 == RandomIndex)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_meteor_start_03");
		}
		else
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("dragon_meteor_start_04");
		}

		mMeteors.push_back(meteor);
	}
}

void CDragonBasePhase1::ClearMeteors()
{
	for (auto& meteor : mMeteors)
	{
		if (meteor && !meteor->IsActive())
		{
			meteor->Destroy(); // 씬에서 제거
		}
	}
	mMeteors.clear(); // 벡터 비우기
}

void CDragonBasePhase1::CreatePeashotBullet()
{
	Engine::FVector3D dragonPos = GetWorldPosition();
	Engine::FVector3D startPos = dragonPos + Engine::FVector3D(-150.0f, 280.0f, 0.0f);
	bool bIsParry = (mPeashotBurstCount == 2);

	// SpawnPoint 사용
	auto bullet = Client::CContentObjectSpawnPoint::SpawnDragonPeashot(m_Scene, startPos, m_FixedAttackDir, bIsParry);

	// 벡터에 보관 및 플래그 설정
	if (bullet)
	{
		if (bIsParry)
		{
			// 패리 투사체는 데미지 공유가 필요 없다면 패스, 필요하다면 아래처럼 설정
			/*
			auto pParryProj = dynamic_cast<Client::CDragonPeashotParryProjectile*>(bullet.Get());
			if (pParryProj) pParryProj->SetSharedHitFlag(m_SharedHitFlag);
			*/
		}
		else
		{
			// ✅ 일반 투사체에 공유 플래그 주입
			auto pNormalProj = dynamic_cast<Client::CDragonPeashotProjectile*>(bullet.Get());
			if (pNormalProj)
			{
				pNormalProj->SetSharedHitFlag(mSharedBeamHitFlag);
			}
		}

		mPeashots.push_back(bullet);
	}

	mPeashotBurstCount++;
}

//void CDragonBasePhase1::CreatePeashotBullet()
//{
//	Engine::FVector3D dragonPos = GetWorldPosition();
//	Engine::FVector3D startPos = dragonPos + Engine::FVector3D(-150.0f, 280.0f, 0.0f);
//
//	// 기본 방향 (혹시 플레이어를 못 찾았을 때를 대비해 왼쪽으로 설정)
//	Engine::FVector3D direction(-1.0f, 0.0f, 0.0f);
//
//	// ✅ 플레이어 찾기 및 방향 계산
//	Client::CCupHead* pPlayer = m_Scene->FindObjectFromType<Client::CCupHead>();
//	if (pPlayer)
//	{
//		// 플레이어의 위치 (약간 위쪽을 조준하도록 보정)
//		Engine::FVector3D targetPos = pPlayer->GetWorldPosition() + Engine::FVector3D(0.0f, 50.0f, 0.0f);
//
//		// 시작 위치에서 목표 위치로 향하는 방향 벡터 계산
//		direction = Engine::CGameEngineMath::TargetTowards2D(
//			Engine::FVector3D::Zero,
//			startPos,
//			targetPos
//		);
//	}
//
//	// ✅ 3번째 발사(인덱스 2)는 패리 투사체
//	if (mPeashotBurstCount == 2)
//	{
//		CDragonPeashotParryProjectile* bullet = m_Scene->CreateObj<CDragonPeashotParryProjectile>("PeashotParryBullet");
//		if (bullet)
//		{
//			bullet->SetWorldPos(startPos);
//			bullet->SetSpeed(800.0f);
//			bullet->SetDirection(direction);
//		}
//	}
//	// ✅ 1, 2번째 발사(인덱스 0, 1)는 일반 투사체
//	else
//	{
//		CDragonPeashotProjectile* bullet = m_Scene->CreateObj<CDragonPeashotProjectile>("PeashotBullet");
//		if (bullet)
//		{
//			bullet->SetWorldPos(startPos);
//			bullet->SetSpeed(800.0f);
//			bullet->SetDirection(direction);
//		}
//	}
//
//	// ✅ 발사 횟수 증가
//	mPeashotBurstCount++;
//}

void CDragonBasePhase1::ClearPeashots()
{
	for (auto& shot : mPeashots)
	{
		if (shot && !shot->IsActive())
		{
			shot->Destroy();
		}
	}
	mPeashots.clear();
}





