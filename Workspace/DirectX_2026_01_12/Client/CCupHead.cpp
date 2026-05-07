#include "pch.h"
#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CAnimation2D.h>
#include <Engine/CColliderOBB2D.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CSpriteComponent.h>

#include <Engine/CPauseSystem.h>
#include <Engine/CGameEngineCooldownTimer.h>

#include "CCupHead.h"

#include "CPeashooter.h"
#include "CJumpDust.h"
#include "CCupHeadHitEffect.h"

#include "CCarrotBeamProjectile.h"
#include "CDragonPeashotProjectile.h"

// SceneManager
#include "CSceneManager.h" 

#include "CCloudPlatform.h"
#include "CDragonLevel.h"

// OverWorldScene
#include "COverWorldLevel.h" 

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCupHead::CCupHead()
	: CSceneObject()
{

}

CCupHead::CCupHead(const CCupHead& Prototype)
	: CSceneObject(Prototype)
{

}

CCupHead::CCupHead(CCupHead&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CCupHead::~CCupHead()
{

}

BOOL CCupHead::Init()
{
	__super::Init();

	this->ReBindingInput();

	// 씬 시작 시, DB에 저장된 치트 상태가 켜져있다면 적용
	if (CCupHeadGameDataBase::DataAcess.bCheatHPMode)
	{
		iPlayerHP = 9999;
		mbCheat = true;
	}

	if (CCupHeadGameDataBase::DataAcess.bCheatCardMode)
	{
		// 치트 모드일 때는 9999개로 설정 (기존 5개)
		iPlayerEXStack = 9999;
	}

	/*
	* \brief 컴포넌트 생성 및 연결
	*/
	this->mRoot = CreateComponent<Engine::CSceneComponent>();
	this->mSprite = CreateComponent<Engine::CSpriteComponent>();
	this->mBody = CreateComponent<Engine::CColliderOBB2D>();
	this->mMovement = CreateComponent<Engine::CMovementComponent>();
	this->SetRootComponent(this->mRoot);

	this->mSprite->SetTexture("NSet.png", TEXT("Texture\\Debug\\NSet.png"));
	this->mSprite->SetWorldScale(150.f, 200.f);
	this->mSprite->SetPivot(0.45f, 0.45f);
	this->mSprite->SetZOrder(Z_Order::Player);
	//this->mSprite->SetZOrder(Z_Order::Player);

	this->mBody->SetBoxSize(FVector2D(80.f, 80.f));
	this->mBody->SetCollisionProfile("Player");
	this->mBody->SetZOrder(Engine::Z_Order::Collider);

	this->mMovement->SetUpdateComponent(mRoot);
	this->mMovement->SetMoveSpeed(500.f);

	this->mRoot->AddChild(this->mSprite);
	this->mRoot->AddChild(this->mBody);

	/*
	* \brief 애니메이션 등록
	*/
	{
		mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();
		mAnimation->AddSequence("Ground_Idle", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Run_Normal", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Ground_Duck_Idle", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Normal_Up", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("Run_Shooting_DiagonalUp", 1.5f, 1.0f, true, false);
		mAnimation->AddSequence("Ground_Duck", 0.3f, 1.0f, false, false); // 앉기 애니메이션은 반복하지 않음
		mAnimation->AddSequence("Hold_Shoot_Straight", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("Ground_DuckShoot", 0.3f, 1.5f, true, false);
		mAnimation->AddSequence("Shoot_Up", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("Run_Shooting_Straigh", 1.0f, 1.0f, true, false);

		mAnimation->AddSequence("Jump", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("Fall", 0.3f, 1.0f, true, false);

		mAnimation->AddSequence("PARRY_PINK", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("PARRY", 0.3f, 1.0f, false, false);
	}

	{
		/*
		* \brief 홀딩 애니메이션
		*/
		// RockOnUP
		mAnimation->AddSequence("HOLD_UP", 1.0f, 1.0f, true, false);
		// RockOnDown
		mAnimation->AddSequence("HOLD_DOWN", 1.0f, 1.0f, true, false);

		// RockOnUP_DIAGONAL_UP
		mAnimation->AddSequence("HOLD_DIAGONAL_UP", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("HOLD_DIAGONAL_DOWN", 1.0f, 1.0f, true, false);
		mAnimation->AddSequence("HOLD_DOWN", 1.0f, 1.0f, true, false);

		mAnimation->AddSequence("HOLD_SHOOTING", 1.0f, 1.0f, true, false);
	}

	{
		mAnimation->AddSequence("HOLD_SHOOTING_DIAGONAL_UP", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("HOLD_SHOOTING_UP", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("HOLD_SHOOTING_DIAGONAL_DOWN", 0.3f, 1.0f, true, false);
		mAnimation->AddSequence("HOLD_SHOOTING_DOWN", 0.3f, 1.0f, true, false);

		mAnimation->AddSequence("DASH_AIR", 0.5f, 1.0f, true, false);
		mAnimation->AddSequence("BOTTOM_DASH", 0.5f, 1.0f, true, false);

		mAnimation->AddSequence("WEAPON_PEASHOT_SPARK", 0.5f, 1.0f, true, false);

		mAnimation->AddSequence("PLAYER_PORTAL", 0.5f, 1.0f, false, false);
		mAnimation->AddSequence("GROUND_INTRO_REGULAR", 2.0f, 1.0f, false, false);

		// 피격 애니메이션
		mAnimation->AddSequence("PLAYER_HIT", 0.5f, 1.0f, false, false);

		// 유령 애니메이션
		mAnimation->AddSequence("Ground_Ghost", 1.0f, 1.0f, true, false);
	}

	{
		mAnimation->AddSequence("EX_UP", 1.0f, 1.0f, false, false);
		mAnimation->AddSequence("Ex_Straight", 1.0f, 1.0f, false, false);
		mAnimation->AddSequence("Ex_Down", 1.0f, 1.0f, false, false);
		mAnimation->AddSequence("Ex_DiagonalUp", 1.0f, 1.0f, false, false);
		mAnimation->AddSequence("Ex_DiagonalDown", 1.0f, 1.0f, false, false);
	}

	/*
	* \brief 애니메이션 콜백 함수 등록
	*/
	{
		mAnimation->SetEndFunction("Ground_Duck", this, &CCupHead::DuckReadyEnd);
		mAnimation->AddNotify("Ground_Duck", 1, this, &CCupHead::DuckReadyNotify);

		mAnimation->SetEndFunction("Hold_Shoot_Straight", this, &CCupHead::ShootReadyEnd);
		mAnimation->AddNotify("Hold_Shoot_Straight", 1, this, &CCupHead::ShootReadyNotify);

		mAnimation->SetEndFunction("Run_Shooting_Straigh", this, &CCupHead::ShootRunReadyEnd);
		mAnimation->AddNotify("Run_Shooting_Straigh", 1, this, &CCupHead::ShootRunReadyNotify);

		mAnimation->SetEndFunction("DASH_AIR", this, &CCupHead::DashRunReadyEnd);
		mAnimation->AddNotify("DASH_AIR", 1, this, &CCupHead::DashRunReadyNotify);

		mAnimation->SetEndFunction("PLAYER_PORTAL", this, &CCupHead::PotalReadyEnd);
		mAnimation->AddNotify("PLAYER_PORTAL", 1, this, &CCupHead::PotalReadyNotify);

		mAnimation->SetEndFunction("GROUND_INTRO_REGULAR", this, &CCupHead::IntroAnimationEnd);
		mAnimation->AddNotify("GROUND_INTRO_REGULAR", 1, this, &CCupHead::IntroAnimationNotify);

	}
	// (OnExAnimationEnd 호출)
	// 모든 EX 애니메이션 종료 시
	// 바인딩 함수
	{
		mAnimation->SetEndFunction("EX_UP", this, &CCupHead::OnExAnimationEnd);
		mAnimation->SetEndFunction("Ex_Straight", this, &CCupHead::OnExAnimationEnd);
		mAnimation->SetEndFunction("Ex_Down", this, &CCupHead::OnExAnimationEnd);
		mAnimation->SetEndFunction("Ex_DiagonalUp", this, &CCupHead::OnExAnimationEnd);
		mAnimation->SetEndFunction("Ex_DiagonalDown", this, &CCupHead::OnExAnimationEnd);
	}

	// 사운드
	{
		this->mAudio = CreateComponent<Engine::CAudioComponent>();

		// Peashooter
		this->mAudio->AddSound("Peashooter_Loop", "player_default_fire_loop_01", true);

		// Spread_Loop
		this->mAudio->AddSound("Spread_Loop", "player_Spread_fire_loop_01", true);

		
		// Jump-Sounds
		this->mAudio->AddSound("Jump_01", "player_jump_01", false);
		this->mAudio->AddSound("Jump_02", "player_jump_02", false);
		this->mAudio->AddSound("Jump_03", "player_jump_03", false);

		// Landing-Sounds
		mAudio->AddSound("Land", "player_land_ground_01", false);

		// Dash-Sound
		this->mAudio->AddSound("Dash_01", "player_dash_01", false);
		this->mAudio->AddSound("Dash_02", "player_dash_02", false);
		this->mAudio->AddSound("Dash_03", "player_dash_03", false);

		// Skill-Impact
		this->mAudio->AddSound("EX_Impact_01", "player_weapon_charge_full_impact_01", false);
		this->mAudio->AddSound("EX_Impact_02", "player_weapon_charge_full_impact_02", false);
		this->mAudio->AddSound("EX_Impact_03", "player_weapon_charge_full_impact_03", false);

		// Parry-Sound
		this->mAudio->AddSound("Parry_Slap", "sfx_player_parry_slap_01", false);
		this->mAudio->AddSound("Parry_Hit", "player_parry_power_up_hit_01", false);
		this->mAudio->AddSound("Parry_Full", "player_parry_power_up_full", false);
		
	}

	/*
* \brief 충돌 센서
*/
	{
		const float fBodyWidth = 100.f;
		const float fBodyHeight = 150.f;
		const float fSensorThickness = 5.f;
		const float fSensorOffset = 2.f;

		// 1. 센서 위치(안쪽 깊이) 설정
		const float fTopInnerOffset = fSensorOffset * 0.0f;
		const float fBottomInnerOffset = fSensorOffset * 0.0f;
		const float fLeftInnerOffset = fSensorOffset * 10.0f;
		const float fRightInnerOffset = fSensorOffset * 10.0f;

		// 2. 센서 크기(너비, 높이) 설정 ---
		// Top
		const float fTopSensorWidth = 50.0f;
		const float fTopSensorHeight = fSensorThickness;
		// Bottom
		const float fBottomSensorWidth = 50.0f;
		const float fBottomSensorHeight = fSensorThickness;
		// Left
		const float fLeftSensorWidth = fSensorThickness;
		const float fLeftSensorHeight = 100.0f;
		// Right
		const float fRightSensorWidth = fSensorThickness;
		const float fRightSensorHeight = 100.0f;



		// 센서 생성 및 적용
		m_TopSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_TopSensor->SetBoxSize(fTopSensorWidth, fTopSensorHeight);
		// 개별 위치 적용
		m_TopSensor->SetRelativePos(0.f, (fBodyHeight / 2.f) - fTopInnerOffset);
		m_TopSensor->SetCollisionOverlapFunc<CCupHead>(this, &CCupHead::OnTopSensorCollision);
		m_TopSensor->SetCollisionEndFunc<CCupHead>(this, &CCupHead::OnTopSensorCollisionEnd);
		m_TopSensor->SetZOrder(Engine::Z_Order::Collider);
		m_TopSensor->SetCollisionProfile("Sensor");
		mBody->AddChild(m_TopSensor);


		m_BottomSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_BottomSensor->SetBoxSize(fBottomSensorWidth, fBottomSensorHeight);
		// 개별 위치 적용
		m_BottomSensor->SetRelativePos(0.f, -(fBodyHeight / 2.f) + fBottomInnerOffset);
		m_BottomSensor->SetCollisionOverlapFunc<CCupHead>(this, &CCupHead::OnBottomSensorCollision);
		m_BottomSensor->SetCollisionEndFunc<CCupHead>(this, &CCupHead::OnBottomSensorCollisionEnd);
		m_BottomSensor->SetZOrder(Engine::Z_Order::Collider);
		m_BottomSensor->SetCollisionProfile("Sensor");
		mBody->AddChild(m_BottomSensor);

		m_LeftSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_LeftSensor->SetBoxSize(fLeftSensorWidth, fLeftSensorHeight);
		// 개별 위치 적용
		m_LeftSensor->SetRelativePos(-(fBodyWidth / 2.f) + fLeftInnerOffset, 0.f);
		m_LeftSensor->SetCollisionOverlapFunc<CCupHead>(this, &CCupHead::OnLeftSensorCollision);
		m_LeftSensor->SetCollisionEndFunc<CCupHead>(this, &CCupHead::OnLeftSensorCollisionEnd);
		m_LeftSensor->SetZOrder(Engine::Z_Order::Collider);
		m_LeftSensor->SetCollisionProfile("Sensor");
		mBody->AddChild(m_LeftSensor);

		m_RightSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_RightSensor->SetBoxSize(fRightSensorWidth, fRightSensorHeight);
		// 개별 위치 적용
		m_RightSensor->SetRelativePos((fBodyWidth / 2.f) - fRightInnerOffset, 0.f);
		m_RightSensor->SetCollisionOverlapFunc<CCupHead>(this, &CCupHead::OnRightSensorCollision);
		m_RightSensor->SetCollisionEndFunc<CCupHead>(this, &CCupHead::OnRightSensorCollisionEnd);
		m_RightSensor->SetZOrder(Engine::Z_Order::Collider);
		m_RightSensor->SetCollisionProfile("Sensor");
		mBody->AddChild(m_RightSensor);

		mBody->SetCollisionBeginFunc(this, &CCupHead::PlayerBodyCollisionBegin);
		mBody->SetCollisionOverlapFunc<CCupHead>(this, &CCupHead::PlayerBodyCollisionOverlap);
		mBody->SetCollisionEndFunc<CCupHead>(this, &CCupHead::PlayerBodyCollisionEnd);

		mBody->SetCollisionProfile("Player");
	}

	{
		m_FirePeashooter.TimerInit(CCupHeadGameDataBase::DataAcess.m_PeashooterFireTime);
		m_FireSpread.TimerInit(CCupHeadGameDataBase::DataAcess.m_SpreadFireTime);
		m_ParryInvincibilityTimer.TimerInit(CCupHeadGameDataBase::DataAcess.mParryinvincibilityTimer);
	}

	return TRUE;
}

BOOL CCupHead::Init(const char* FileName)
{
	__super::Init(FileName);


	return TRUE;
}

HRESULT CCupHead::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	CCupHead::ProcessInputPause();

	// HP 9999 치트 함수
	CCupHead::CheatModeHp();

	// 카드 Stack 9999 치트 함수
	CCupHead::CheatModeCardStack();

	// 화면에 플레이어가 없다면(X축)
	if (IsKillOutOfScreenScreenX() == true)
	{
		CCupHead::ProcessXPosState(DeltaTime);
	}

	//  화면에 플레이어가 없다면(Y축)
	if (IsKillPlayerOnFallBelowY() == true)
	{
		// 이 Y체크 함수를 켜준다.
		CCupHead::ProcessYPosState(DeltaTime);
	}

	// 유령 상태 로직 처리
	CCupHead::ProcessGhostState(DeltaTime);

	// 입력 상태 처리 (EX 포함스)
	CCupHead::ProcessInput();

	CCupHead::UpdateCreateExEffect(DeltaTime);

	// Bullet Type 교체 함수
	CCupHead::ProcessBulletTypeChange();
	
	// 무적 상태 업데이트
	CCupHead::UpdateInvincibility(DeltaTime);

	// Parry 후 무적 상태 업데이트
	CCupHead::UpdateInvincibilityForParryCooldown(DeltaTime);

	// 총알 쿨타임 시간 업데이트
	CCupHead::UpdateFireCooldown(DeltaTime);

	if (!this->GetIsHeld())
	{
		SCENE_KET_MGR->IsPress("Jump") ? SetJumpPressed(true) : SetJumpPressed(false);
		// 점프 입력 처리
		CCupHead::ProcessJumpInput();
	}
	
	// Potal 이벤트 처리
	CCupHead::ProcessPotalEvent();

	// Potal Animation 끝났는지 체크하는 함수
	CCupHead::PotalAnimationEndCheck();

	// Parry 점프 파워
	CCupHead::UpdateParryJumpPower();

	// 대쉬 쿨다운
	CCupHead::UpdateDashCooldown(DeltaTime);
	// 대쉬 입력 처리
	CCupHead::ProcessDashInput();
	// 대쉬 업데이트
	CCupHead::UpdateDash(DeltaTime);

	// 땅에 있는지 없는 지 확인
	CCupHead::UpdateGroundedState();

	// 중력 및 수직 이동 처리
	CCupHead::UpdateGravity(DeltaTime);
	// 이동 처리
	CCupHead::ProcessMovement(DeltaTime);

	// 캐릭터 방향 전환 처리
	CCupHead::UpdateDirect(DeltaTime);

	return S_OK;
}

HRESULT CCupHead::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	// 총알 쏘기 및 사운드 처리
	CCupHead::ProcessShooting(DeltaTime);
	

	// Flip 처리, Ducking 처리
	CCupHead::ProcessFlipAndDucking();

	//ComputeState: 어떤 상태여야 하는지 결정
	const ECupHeadState nextState = CCupHead::ComputeState();

	//ApplyState: 상태 적용
	CCupHead::ApplyState(nextState);

	// Parry는 한번만 되야하기 때문에 마지막에 false;
	CCupHead::ProcessParryState();

	return S_OK;
}

HRESULT CCupHead::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCupHead::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CCupHead::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);


	return S_OK;
}

HRESULT CCupHead::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);


	return S_OK;
}

HRESULT CCupHead::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CCupHead::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);


	if (Engine::CImGui::Get_Instance()->GetRunImGui() == TRUE)
	{
		ImGui::Begin("Player Info");
		ImGui::Text("Player Pos : x : %.2f, y : %.2f", mRoot->GetWorldPosition().x, mRoot->GetWorldPosition().y);
		ImGui::Text("Current State: %d", static_cast<int>(m_State));

		ImGui::Text("CurrentParryCount %d", iPlayerEXStack);
		ImGui::Text("CurrentHP %d", iPlayerHP);
		
		std::string strBulletType = {};
		this->GetBulletType() == Client::Bullet_Type::Type::CPeashooter ? strBulletType = "Peashooter" : strBulletType = "Spread";
		ImGui::Text("Bullet_Type %s", strBulletType.c_str());


		ImGui::End();
	}

	return S_OK;
}

CCupHead* CCupHead::Clone()
{
	return new CCupHead(*this);
}

// --- 충돌 콜백 함수들 (기존과 동일) ---
#pragma region Collision Callbacks
void CCupHead::OnTopSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{
		m_bIsBlockedUp = TRUE;
	}

	//if (Dest->GetProfile()->mName == "StaticObject")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedUp = TRUE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedUp = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;
}

void CCupHead::OnTopSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{

		m_bIsBlockedUp = FALSE;
	}

	//if (Dest->GetProfile()->mName == "StaticObject")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedUp = FALSE;
	}

	//if (Dest->GetProfile()->mChannel == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedUp = FALSE;
	}

}

void CCupHead::OnBottomSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{
		// 일반 바닥 파란색이 아니라면
		m_bIsBlockedDown = TRUE;
		m_bIsOnThroughPlatform = FALSE;
		m_bIsFallingThrough = FALSE;
	}

	//if (Dest->GetProfile()->mName == "Through_PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Through_PixelCollision)
	{
		m_bIsOnThroughPlatform = TRUE;

		// 1. 이미 내려가는 중이라면, 계속 바닥을 무시하고 내려간다!!!
		if (m_bIsFallingThrough)
		{
			m_bIsBlockedDown = FALSE;
			return;
		}

		// 2. 아래키 + 점프키를 눌러 내려가기 시작하는 조건
		if (this->GetDuck() && SCENE_KET_MGR->IsDown("Jump"))
		{
			m_bIsFallingThrough = TRUE; // 응 내려가는 중
			m_bIsBlockedDown = FALSE;   // 바닥 막힘 해제

			return; // 새벽 오전 2시 13분 ㅅㅂ 죽겠다
		}

		// 좀 되라 시발것
		m_bIsBlockedDown = TRUE;
	}

	//if (Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedDown = TRUE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedDown = TRUE;
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::CloudPlatform)
	{
		m_bIsBlockedDown = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;

}

void CCupHead::OnBottomSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "Through_PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision ||
		Dest->GetProfile()->mChannel == ECollisionChannel::Through_PixelCollision)
	{
		m_bIsBlockedDown = FALSE;
		m_bIsOnThroughPlatform = FALSE;
	}

	//if (Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedDown = FALSE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedDown = FALSE;
	}

	// CloudPlatform 채널 체크 추가 (이 부분이 없으면 구름에서 내려와도 계속 땅으로 인식됨)
	if (Dest->GetProfile()->mChannel == ECollisionChannel::CloudPlatform)
	{
		m_bIsBlockedDown = FALSE;

		// 구름에서 벗어났으므로 현재 플랫폼 포인터도 초기화
		SetCurrentPlatform(nullptr);
	}

}

void CCupHead::OnLeftSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{

		m_bIsBlockedLeft = TRUE;
	}

	//if (Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{

		m_bIsBlockedLeft = TRUE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedLeft = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;

}

void CCupHead::OnLeftSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{

		m_bIsBlockedLeft = FALSE;
	}

	//if (Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{

		m_bIsBlockedLeft = FALSE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedLeft = FALSE;
	}

}

void CCupHead::OnRightSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{

		m_bIsBlockedRight = TRUE;
	}

	//if (Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{

		m_bIsBlockedRight = TRUE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedRight = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;

}
void CCupHead::OnRightSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision)
	{
		m_bIsBlockedRight = FALSE;
	}

	//if (Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedRight = FALSE;
	}

	//if (Dest->GetProfile()->mName == "PotatoBossCollider")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoBossCollider)
	{
		m_bIsBlockedRight = FALSE;
	}

}


void CCupHead::PlayerBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 치트 모드일 때 대미지 안 받음.
	if (mbCheat == true)
	{
		return;
	}

	if (m_ParryInvincibilityTimer.IsReadyTime() == false)
	{
		return;
	}

	if (m_bIsUsingEX == true)
	{
		return;
	}

	if (Dest->GetProfile()->mChannel == Engine::ECollisionChannel::PotatoAttackBall)
	{
		CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);


		std::cout << "감자 볼 데미지 받는 중" << std::endl;
	}

	if (Dest->GetProfile()->mChannel == Engine::ECollisionChannel::OnionAttackTearsProjectile)
	{
		CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

		std::cout << "양파 눈물 데미지 받는 중" << std::endl;


	}

	if (Dest->GetProfile()->mChannel == Engine::ECollisionChannel::CarrotilleryProjectile)
	{
		CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

		std::cout << "당근 미사일 데미지 받는 중" << std::endl;

	}

	if (Dest->GetProfile()->mChannel == Engine::ECollisionChannel::CarrotBeamProjectile)
	{
		CCarrotBeamProjectile* pBeam = dynamic_cast<CCarrotBeamProjectile*>(Dest->GetOwner());

		if (pBeam && pBeam->TryApplyDamage())
		{

			CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

			std::cout << "당근 빔 데미지 받는 중" << std::endl;

		}

	}

	if (Dest->GetProfile()->mChannel == Engine::ECollisionChannel::DragonBeam)
	{
		CDragonPeashotProjectile* pDragonBeam = dynamic_cast<CDragonPeashotProjectile*>(Dest->GetOwner());

		if (pDragonBeam && pDragonBeam->TryApplyDamage())
		{

			CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

			std::cout << "드래곤 빔 데미지 받는 중" << std::endl;

		}

	}

	/////// Dragon /////////
	if (Dest->GetProfile()->mChannel == ECollisionChannel::MeteoProjectile)
	{
		CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

		std::cout << "메테오 데미지 받는 중" << std::endl;
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::FireSmokeCollider)
	{
		CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

		std::cout << "용의 콧물 데미지 받음(불)" << std::endl;
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::FireWorkAttack)
	{
		CCupHead::TakeDamage(CCupHeadGameDataBase::DataAcess.PLAYER_DAMAGE);

		std::cout << "파이어 워크 공격 받음" << std::endl;
	}
}

void CCupHead::PlayerBodyCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	// 1. 패리 가능한 오브젝트인지 확인
	bool bIsParryable = (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoParryBall ||
		Dest->GetProfile()->mChannel == ECollisionChannel::OnionAttackTearsParryProjectile ||
		Dest->GetProfile()->mChannel == ECollisionChannel::ParryBead ||
		Dest->GetProfile()->mChannel == ECollisionChannel::DragonParryBeam);

	if (bIsParryable)
	{
		
		// 1. 겹치고 있는 중에 점프 키를 눌렀는가?
		// (단, 무적 상태가 아닐 때만,)
		if (!m_bIsInvincible && SCENE_KET_MGR->IsPress("Jump"))
		{
			
			//2. 패리 성공 시 Parry 무적 타이머를 초기화하여 연속 호출 방지
			m_ParryInvincibilityTimer.TimerInit(CCupHeadGameDataBase::DataAcess.mParryinvincibilityTimer);

			this->SetParry(true);
		}
	}
}

void CCupHead::PlayerBodyCollisionEnd(Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PotatoParryBall ||
		Dest->GetProfile()->mChannel == ECollisionChannel::OnionAttackTearsParryProjectile ||
		Dest->GetProfile()->mChannel == ECollisionChannel::ParryBead ||
		Dest->GetProfile()->mChannel == ECollisionChannel::DragonParryBeam)
	{
		this->SetParry(false);
	}
}
#pragma endregion

//애니메이션 이벤트 콜백 함수들
#pragma region Animation Callbacks
void CCupHead::DuckReadyEnd()
{
	this->SetDucking(false);
}

void CCupHead::DuckReadyNotify()
{

}

void CCupHead::ShootReadyEnd()
{
	/* 필요 시 총알 발사 후딜레이 등*/
	this->SetShooting(false);

}
void CCupHead::ShootReadyNotify()
{
	/* 필요 시 총알 발사 타이밍에 사용 */
	this->SetShooting(true);
}

void CCupHead::ShootRunReadyEnd()
{
	/* 필요 시 총알 발사 후딜레이 등에 사용 */
	this->SetShooting(false);
}

void CCupHead::ShootRunReadyNotify()
{
	/* 필요 시 총알 발사 타이밍에 사용 */

}
void CCupHead::DashRunReadyEnd()
{

}
void CCupHead::DashRunReadyNotify()
{
	
}

void CCupHead::PotalReadyEnd()
{
	
}

void CCupHead::PotalReadyNotify()
{

}

void CCupHead::IntroAnimationEnd()
{

	this->SetIntroAnimation(false);
}

void CCupHead::IntroAnimationNotify()
{

}

/// 일단 여기에다가 모아둠
void CCupHead::UpdateFireCooldown(float DeltaTime)
{
	m_FirePeashooter.UpdateTime(DeltaTime);
	m_FireSpread.UpdateTime(DeltaTime);
}

void CCupHead::UpdateDashCooldown(float DeltaTime)
{
	// 대쉬 쿨다운 업데이트
	if (m_DashCooldownTimer > 0.0f)
	{
		m_DashCooldownTimer -= DeltaTime;
		if (m_DashCooldownTimer <= 0.0f)
		{
			m_bCanDash = true;
		}
	}

	// 착지 시 공중 대쉬 리셋
	if (m_bIsGrounded && m_bDashUsedInAir)
	{
		m_bDashUsedInAir = false;
	}
}

#pragma endregion



void CCupHead::UpdateDash(FLOAT DeltaTime)
{
	if (m_bIsDashing)
	{
		if (m_bIsDash == true)
		{
			CreateDashDust();

			m_bIsDash = false;
		}
		

		m_DashTimer -= DeltaTime;

		// 타이머 종료 시 애니메이션 및 중력 재개
		if (m_DashTimer <= 0.0f)
		{
			
			m_bIsDashing = false;
			m_bDashMoving = false;
			m_bIsAirDashing = false;  // 공중 대쉬 종료 → 중력 다시 적용!
			mMovement->SetMoveSpeed(500.f);
		}
	}
}

void CCupHead::UpdateParryJumpPower()
{
	if (this->GetIsParry())
	{
		m_VerticalVelocity = m_JumpPower;
	}
}

void CCupHead::UpdateGroundedState()
{
	/*
	* \brief 바닥 감지
	*/
	if (m_bIsBlockedDown && m_VerticalVelocity <= 0.0f)
	{
		m_bIsGrounded = TRUE;
	}
	else
	{
		m_bIsGrounded = FALSE;
	}
}

void CCupHead::ProcessJumpInput()
{
	// 1. 점프 시작
	if (SCENE_KET_MGR->IsDown("Jump") && m_bIsGrounded)
	{
		// 
		if (m_bIsOnThroughPlatform && this->GetDuck())
		{
			return;  // 통과 중에는 점프 불가
		}

		// Landing false;
		m_bIslanding = false;

		m_VerticalVelocity = m_JumpPower;
		m_bIsPrevJump = true;
		m_bIsJumping = true;
		m_JumpHoldTimer = 0.0f;

		// 점프 사운드
		CCupHead::Jump_SoundOn(true);
	}

	// 2. 점프 키를 놓으면 추가 상승력 중단
	if (SCENE_KET_MGR->IsUp("Jump") && m_bIsJumping)
	{
		m_bIsJumping = FALSE;
	}

	// 3. 착지 시 초기화
	if (m_bIsGrounded && !SCENE_KET_MGR->IsDown("Jump"))
	{
		// 만약에 landing이 false야?
		if (m_bIslanding == false && m_bIsPrevJump == true)
		{
			// 1번 점프 Dust 생선
			CCupHead::CreateJumpDust();
			// true 이렇게 해주면 한번만.

			m_bIslanding = true;
			CCupHead::Land_SoundOn(true);
		}

		m_bIsJumping = FALSE;
	}
}

void CCupHead::ProcessDashInput()
{
	if (!m_bCanDash || m_bIsDashing)
		return;

	bool bDashRightPressed = SCENE_KET_MGR->IsPress("DashRight");
	bool bDashLeftPressed = SCENE_KET_MGR->IsPress("DashLeft");

	// 사운드 초기화
	m_bIsDashSoundPlaying = false;

	// 오른쪽 + Shift (이번 프레임에 처음 눌림)
	if (bDashRightPressed && !m_bPrevDashRightPressed && m_bIsGrounded)
	{
		SetDirect(false);

		m_bIsDash = true;

		m_bIsDashing = true;
		m_bDashMoving = true;
		m_bIsAirDashing = false;  // 지상 대쉬는 중력 영향 받음
		m_DashTimer = m_DashDuration;
		m_bCanDash = false;
		m_DashCooldownTimer = m_DashCooldown;

		if (!m_bIsDashSoundPlaying)
		{
			CCupHead::Dash_SoundOn(true);
			m_bIsDashSoundPlaying = true;
		}
	}
	// 왼쪽 + Shift (이번 프레임에 처음 눌림)
	else if (bDashLeftPressed && !m_bPrevDashLeftPressed && m_bIsGrounded)
	{
		SetDirect(true);

		m_bIsDash = true;

		m_bIsDashing = true;
		m_bDashMoving = true;
		m_bIsAirDashing = false;  // 지상 대쉬는 중력 영향 받음
		m_DashTimer = m_DashDuration;
		m_bCanDash = false;
		m_DashCooldownTimer = m_DashCooldown;

		if (!m_bIsDashSoundPlaying)
		{
			CCupHead::Dash_SoundOn(true);
			m_bIsDashSoundPlaying = true;
		}
	}

	// 공중 대쉬 - 중력 무시!
	if (!m_bIsGrounded && !m_bDashUsedInAir)
	{
		if (bDashRightPressed && !m_bPrevDashRightPressed)
		{
			SetDirect(false);

			m_bIsDash = true;

			m_bIsDashing = true;
			m_bDashMoving = true;
			m_bIsAirDashing = true;   // 공중 대쉬 플래그 ON (중력 무시)
			m_VerticalVelocity = 0.0f; // 수직 속도 즉시 리셋
			m_DashTimer = m_DashDuration;
			m_bCanDash = false;
			m_bDashUsedInAir = true;
			m_DashCooldownTimer = m_DashCooldown;

			if (!m_bIsDashSoundPlaying)
			{
				CCupHead::Dash_SoundOn(true);
				m_bIsDashSoundPlaying = true;
			}
		}
		else if (bDashLeftPressed && !m_bPrevDashLeftPressed)
		{
			SetDirect(true);

			m_bIsDash = true;

			m_bIsDashing = true;
			m_bDashMoving = true;
			m_bIsAirDashing = true;   // 공중 대쉬 플래그 ON (중력 무시)
			m_VerticalVelocity = 0.0f; // 수직 속도 즉시 리셋
			m_DashTimer = m_DashDuration;
			m_bCanDash = false;
			m_bDashUsedInAir = true;
			m_DashCooldownTimer = m_DashCooldown;

			if (!m_bIsDashSoundPlaying)
			{
				CCupHead::Dash_SoundOn(true);
				m_bIsDashSoundPlaying = true;
			}
		}
	}

	// 이전 프레임 상태 저장
	m_bPrevDashRightPressed = bDashRightPressed;
	m_bPrevDashLeftPressed = bDashLeftPressed;
}

void CCupHead::ProcessMovement(float DeltaTime)
{
	// EX 스킬 사용 중이면 이동 불가
	if (m_bIsUsingEX)
	{
		return;
	}


	// 대쉬 중이 아니고, 홀드 중이 아닐 때만 일반 이동
	if (!this->GetIsHeld() && !m_bDashMoving)
	{
		if (this->GetRight() && !this->GetBlockRight() && !this->GetDuck())
		{
			this->mMovement->AddMove(this->mRoot->GetAxis(EAxis::X));
		}

		if (this->GetLeft() && !this->GetBlockLeft() && !this->GetDuck())
		{
			this->mMovement->AddMove(this->mRoot->GetAxis(EAxis::X) * -1.0f);
		}

		const bool isTryingToMove = (this->GetRight() || this->GetLeft()); // PreUpdate용 지역 변수

		// 이동 먼지 이펙트 처리
		if (isTryingToMove && m_bIsGrounded)
		{
			m_MoveTime += DeltaTime;
			if (m_MoveTime >= m_MoveDustInterval)
			{
				m_MoveTime = 0.f;
				CreateMoveDust();
			}
		}
		else
		{
			m_MoveTime = 0.f;
		}

	}
	else if (m_bDashMoving)
	{
		FVector3D dashDirection;

		// 왼쪽을 보고 있다면
		if (GetDirect() == true)
		{
			// 왼쪽으로 대쉬
			dashDirection = FVector3D(-1, 0, 0);
		}
		// 오른쪽을 보고 있다면
		else
		{
			// 오른쪽으로 대쉬
			dashDirection = FVector3D(1, 0, 0);
		}

		bool bHitWall = false;

		if (GetDirect() == true && GetBlockLeft() == true)
		{
			bHitWall = true;
		}

		// 오른쪽을 보면서 오른쪽 벽에 부딪혔나?
		if (GetDirect() == false && GetBlockRight() == true)
		{
			bHitWall = true;
		}

		// 벽에 막혔다면 이동 중단 
		if (bHitWall == true)
		{
			// 대쉬 이동 정지
			m_bDashMoving = false;
			// 공중 대쉬 플래그 해제
			m_bIsAirDashing = false;
			// 일반 이동 속도로 복귀
			mMovement->SetMoveSpeed(500.f);
		}
		else
		{
			// 공중 대쉬인지 지상 대쉬인지에 따라 속도 결정
			float currentDashSpeed;

			// 공중 대쉬 중이면
			if (m_bIsAirDashing == true)
			{
				currentDashSpeed = m_AirDashPower;
			}
			// 지상 대쉬 중이면
			else
			{
				currentDashSpeed = m_DashPower;
			}

			// 속도 적용 후 실제 이동!
			mMovement->SetMoveSpeed(currentDashSpeed);
			mMovement->AddMove(dashDirection);
		}
	}
}

void CCupHead::ProcessPotalEvent()
{
	if (SCENE_KET_MGR->IsDown("Interact"))
	{
		m_bIsPortal = true;
	}
}

void CCupHead::ProcessInput()
{
	// "V"키 누를 시 EX 스킬 발동
	if (SCENE_KET_MGR->IsDown("EX_Skill")) 
	{
		CCupHead::TryUseEXSkill();
	}


	//////////////////
	// 입력 풀링 확인//
	////////////////
	SCENE_KET_MGR->IsPress("MoveUp") ? SetUp(true) : SetUp(false);

	SCENE_KET_MGR->IsPress("MoveRight") ? SetRight(true) : SetRight(false);

	SCENE_KET_MGR->IsPress("MoveLeft") ? SetLeft(true) : SetLeft(false);

	SCENE_KET_MGR->IsPress("BasicFire") ? SetShooting(true) : SetShooting(false);

	SCENE_KET_MGR->IsPress("MoveDown") ? SetDuck(true) : SetDuck(false);

	SCENE_KET_MGR->IsPress("Hold") ? SetIsHeld(true) : SetIsHeld(false);
}

void CCupHead::ProcessShooting(float DeltaTime)
{
	if (SCENE_KET_MGR->IsPress("BasicFire") && m_bDashMoving == false)
	{
		if (this->GetBulletType() == Client::Bullet_Type::Type::CPeashooter)
		{
			// 쿨다운이 준비되었으면 총알 발사
			CCupHead::FirePeashooterBasic(DeltaTime); // 발사 로직은 그대로 호출

			// 발사 루프 사운드를 재생 (아직 재생 중이 아니라면)
			if (!m_bIsShootingSoundPlaying)
			{
				m_bIsShootingSoundPlaying = true;

				CCupHead::Peashooter_SoundOn(m_bIsShootingSoundPlaying);
			}
		}
		else if (this->GetBulletType() == Client::Bullet_Type::Type::Spread)
		{
			CCupHead::FireSpreadBasic(DeltaTime); // 발사 로직은 그대로 호출

			if (!m_bIsShootingSoundPlaying)
			{
				m_bIsShootingSoundPlaying = true;

				CCupHead::Spread_SoundOn(m_bIsShootingSoundPlaying);
			}
		}
	}
	// [발사 종료]
	else
	{
		// 이전에 발사 중이었다면 사운드를 멈춤
		if (m_bIsShootingSoundPlaying)
		{
			m_bIsShootingSoundPlaying = false;
			CCupHead::Peashooter_SoundOn(m_bIsShootingSoundPlaying);
			CCupHead::Spread_SoundOn(m_bIsShootingSoundPlaying);
		}
	}
}

void CCupHead::ProcessFlipAndDucking()
{
	// '앉기 시작' 상태는 키가 처음 눌리는 프레임에만 true가 됩니다.
	if (m_Scene->GetInput()->IsDown("MoveDown"))
	{
		SetDucking(true);
	}

	if (m_Scene->GetInput()->IsUp("MoveDown"))
	{
		SetDucking(false);
	}

	// 방향 플래그 설정
	if (SCENE_KET_MGR->IsDown("MoveLeft"))
	{
		SetDirect(true); // 왼쪽 보기
	}
	if (SCENE_KET_MGR->IsDown("MoveRight"))
	{
		SetDirect(false); // 오른쪽 보기
	}
}

void CCupHead::ProcessParryState()
{
	// 패리 상태는 한 프레임만 유지되어야 하므로, 상태를 적용한 후에 false로 설정합니다.
	if (this->GetIsParry())
	{
		this->SetParry(false);
	}
}


// ex 관련
bool CCupHead::AddPlayerEXStack()
{
	if (true == IsEXMax)
	{
		fPlayerEXGauge = 0.0f;
		iPlayerEXStack = 5;

		return true;
	}

	if (iPlayerEXStack < 5)
	{
		++iPlayerEXStack;

		if (iPlayerEXStack == 5)
		{
			fPlayerEXGauge = 0.0f;
			iPlayerEXStack = 5;
		}

		return true;
	}
	else
	{
		return false;
	}

	return true;
}

void CCupHead::PotalAnimationEndCheck()
{
	if (mAnimation->IsAnimationEnd())
	{
		m_bIsPortal_in_progress = true;
	}
}

void CCupHead::TakeDamage(const int& _Damage)
{
	// 1. 이미 무적 상태이거나 죽은 상태면 데미지 무시
	if (m_bIsInvincible || iPlayerHP <= 0)
	{
		return;
	}

	// 2. HP 감소
	this->iPlayerHP = (iPlayerHP - _Damage);

	if (iPlayerHP <= 0)
	{
		iPlayerHP = 0;

		// 사망했을 때, Ghost 상태로 전환하고, 타이머를 초기화함.
		m_State = ECupHeadState::Ghost;
		mIsInputPause = true;

		// 타이머 초기화 (유령 타이머)
		m_GameOverTimer.TimerInit(CCupHeadGameDataBase::DataAcess.GAME_OVER_DELAY);

		// 충돌체 비활성화
		if (mBody)
		{
			mBody->SetEnable(FALSE);
		}

	}
	else
	{
		// 3. 피격 상태 진입 (애니메이션 재생용)
		CCupHead::ApplyState(ECupHeadState::Hit);

		// 4. 무적 타이머 시작
		m_bIsInvincible = true;
		m_InvincibleTimer = m_MaxInvincibleTime;
		m_BlinkTimer = 0.0f;

		// 5. 피격 이펙트 생성
		CCupHead::CreateHitEffect();
	}
}

void CCupHead::CheatModeHp()
{
	// F1 키를 누르면 HP 치트 토글
	if (SCENE_KET_MGR->IsDown("CheatHP"))
	{
		// 1. 치트가 꺼져있다면 -> 켠다
		if (CCupHeadGameDataBase::DataAcess.bCheatHPMode == false)
		{
			// [핵심] 현재 플레이어의 HP를 백업
			CCupHeadGameDataBase::DataAcess.iOriginalHP = this->iPlayerHP;

			// 치트 적용
			SetPlayerHP(9999);
			CCupHeadGameDataBase::DataAcess.bCheatHPMode = true;
			mbCheat = true;

			std::cout << "[Cheat] HP Infinite ON (Saved HP: " << CCupHeadGameDataBase::DataAcess.iOriginalHP << ")" << std::endl;
		}
		// 2. 치트가 켜져있다면 -> 끈다
		else
		{
			// 백업해둔 원래 HP로 복구
			int restoreHP = CCupHeadGameDataBase::DataAcess.iOriginalHP;

			// 혹시라도 0 이하라면 기본값 3으로
			if (restoreHP <= 0)
			{
				restoreHP = 3;
			}

			SetPlayerHP(restoreHP);

			CCupHeadGameDataBase::DataAcess.bCheatHPMode = false;
			mbCheat = false;

			std::cout << "[Cheat] HP Infinite OFF (Restored HP: " << restoreHP << ")" << std::endl;
		}
	}
}

void CCupHead::CheatModeCardStack()
{
	// F2 키를 누르면 카드 치트 토글
	if (SCENE_KET_MGR->IsDown("CheatCardStack"))
	{
		// 1. 치트가 꺼져있다면 -> 켠다
		if (CCupHeadGameDataBase::DataAcess.bCheatCardMode == false)
		{
			// 현재 플레이어의 카드 스택을 백업
			CCupHeadGameDataBase::DataAcess.iOriginalCardStack = this->iPlayerEXStack;

			// [수정] 치트 적용 시 9999개로 설정
			SetPlayerEXStack(9999);
			CCupHeadGameDataBase::DataAcess.bCheatCardMode = true;

			std::cout << "[Cheat] Card Infinite ON (Saved Stack: " << CCupHeadGameDataBase::DataAcess.iOriginalCardStack << ")" << std::endl;
		}
		// 2. 치트가 켜져있다면 -> 끈다
		else
		{
			// 백업해둔 원래 스택으로 복구
			SetPlayerEXStack(CCupHeadGameDataBase::DataAcess.iOriginalCardStack);

			CCupHeadGameDataBase::DataAcess.bCheatCardMode = false;

			std::cout << "[Cheat] Card Infinite OFF (Restored Stack: " << CCupHeadGameDataBase::DataAcess.iOriginalCardStack << ")" << std::endl;
		}
	}
}

void CCupHead::ProcessBulletTypeChange()
{
	if (SCENE_KET_MGR->IsDown("BulletType_Change"))
	{
		if (mBulletType == Client::Bullet_Type::Type::CPeashooter)
		{
			mBulletType = Client::Bullet_Type::Type::Spread;
		}
		else if (mBulletType == Client::Bullet_Type::Type::Spread)
		{
			mBulletType = Client::Bullet_Type::Type::CPeashooter;
		}
	}
}

void CCupHead::UpdateInvincibility(float DeltaTime)
{
	if (m_bIsInvincible)
	{
		m_InvincibleTimer -= DeltaTime;
		m_BlinkTimer += DeltaTime;

		// 부드러운 깜빡임: 사인 곡선을 이용해 불투명도 보간
		const float minOpacity = 0.3f;
		const float maxOpacity = 1.0f;
		const float blinkPeriod = 0.5f; // 한 사이클(페이드인+페이드아웃) 지속 시간(초) — 조정 가능
		const float PI = XM_PI;

		// 0..1 범위의 phase
		float phase = m_BlinkTimer / blinkPeriod;
		phase -= std::floor(phase);

		// 사인 기반 부드러운 보간: t==0 -> minOpacity, t==0.5 -> maxOpacity, t==1 -> minOpacity
		float t = 0.5f * (1.0f + std::sinf(phase * 2.0f * PI));
		float opacity = minOpacity + (maxOpacity - minOpacity) * t;

		mSprite->SetOpacity(opacity);

		// 무적 종료 처리
		if (m_InvincibleTimer <= 0.0f)
		{
			m_bIsInvincible = false;
			mSprite->SetOpacity(1.0f); // 완전 복구
			m_BlinkTimer = 0.0f;
		}
	}
}

void CCupHead::CreateHitEffect()
{
	// 피격 이펙트 생성 (임시로 SceneObject 사용, 필요시 전용 클래스 사용)
	Client::CCupHeadHitEffect* hitEffect = m_Scene->CreateObj<Client::CCupHeadHitEffect>("HitEffect");
	hitEffect->SetName("HitEffect");
	hitEffect->SetZOrder(Engine::Z_Order::Effect);

	// 위치 설정 (플레이어 위치)
	hitEffect->GetRootComponent()->SetWorldPos(mRoot->GetWorldPosition());
}

void CCupHead::OnExAnimationEnd()
{
	// EX 상태 해제 -> 다시 ComputeState가 정상 동작하여 Idle/Fall로 돌아감
	m_bIsUsingEX = false;
	m_CurrentEXState = ECupHeadState::None;
}

void CCupHead::TryUseEXSkill()
{
	// 1. 이미 사용 중이거나, 게이지가 부족하면 리턴 (게이지 체크 로직은 본인 상황에 맞게)
	if (m_bIsUsingEX || iPlayerEXStack < 1)
	{

		return;
	}

	// 2. 게이지 소모
	iPlayerEXStack--;
	// UI 갱신 등이 필요하면 여기서 호출

	// 3. 플래그 활성화
	m_bIsUsingEX = true;

	// 4. 방향키 조합에 따라 어떤 EX를 쓸지 결정
	bool bUp = GetUp();
	bool bDown = GetDuck(); // 혹은 Down 키
	bool bDiagUp = mTryingToMoveDiagonallyUp;
	bool bDiagDown = mTryingToMoveDiagonallyDown;
	bool bGrounded = GetIsGrounded();

	if (bDiagUp)
	{
		m_CurrentEXState = ECupHeadState::EX_DiagonalUp;
	}
	else if (bDiagDown && !bGrounded) // 공중에서만 대각선 아래 가능하다고 가정 (원작 반영)
	{
		m_CurrentEXState = ECupHeadState::EX_DiagonalDown;
	}
	else if (bUp)
	{
		m_CurrentEXState = ECupHeadState::EX_Up;
	}
	else if (bDown && !bGrounded) // 공중에서만 아래 가능
	{
		m_CurrentEXState = ECupHeadState::EX_Down;
	}
	else
	{
		m_CurrentEXState = ECupHeadState::EX_Straight;
	}

	CCupHead::CreateCharge_Up_Ex_Effect();
	CCupHead::EX_ImpactSoundOn(true);

	// 5. 공중이라면 수직 속도 0으로 초기화 (즉시 멈춤)
	m_VerticalVelocity = 0.0f;
}

void CCupHead::UpdateInvincibilityForParryCooldown(float DeltaTime)
{
	m_ParryInvincibilityTimer.UpdateTime(DeltaTime);
}

void CCupHead::CreateSpreadRadial(float offsetX, float offsetY, int count, float startAngle /*= 0.0f*/, float rangeAngle /*= 360.0f*/, Client::ESpreadPattern::Type pattern)
{
	// 카운트 없으면 리턴
	if (count <= 0)
	{
		return;
	}

	float angleStep = 0.0f;

	switch (pattern)
	{
	case ESpreadPattern::None:
	{
		ERR_MSG_BOX("CreateSpreadRadial함수에서 Pattern을 안 잡아줬어!");
		break;
	}
	case Client::ESpreadPattern::Circle:
	{
		// 원형: 360도 등분 (끝점 겹치지 않음)
		angleStep = rangeAngle / (float)count;

		break;
	}
	case Client::ESpreadPattern::Fan:
	{
		// 부채꼴: 양 끝 포함
		angleStep = (count > 1) ? (rangeAngle / (float)(count - 1)) : 0.0f;
		break;
	}
	default:
		break;
	}

	for (int i = 0; i < count; ++i)
	{
		const float currentAngle = startAngle + (angleStep * i);
		CreateSpread(offsetX, offsetY, currentAngle);
	}

}

void CCupHead::CreateSpreadRadial_EX(float offsetX, float offsetY, int count, float startAngle, float rangeAngle, Client::ESpreadPattern::Type pattern)
{
	// 카운트 없으면 리턴
	if (count <= 0)
	{
		return;
	}

	float angleStep = 0.0f;

	switch (pattern)
	{
	case ESpreadPattern::None:
	{
		ERR_MSG_BOX("CreateSpreadRadial_EX함수에서 Pattern을 안 잡아줬어!");
		break;
	}
	case Client::ESpreadPattern::Circle:
	{
		// 원형: 360도 등분 (끝점 겹치지 않음)
		angleStep = rangeAngle / (float)count;

		break;
	}
	case Client::ESpreadPattern::Fan:
	{
		// 부채꼴: 양 끝 포함
		angleStep = (count > 1) ? (rangeAngle / (float)(count - 1)) : 0.0f;
		break;
	}
	default:
		break;
	}

	for (int i = 0; i < count; ++i)
	{
		const float currentAngle = startAngle + (angleStep * i);
		CreateSpread_EX(offsetX, offsetY, currentAngle);
	}
}

void CCupHead::UpdateCreateExEffect(float DeltaTime)
{
	switch (mBulletType)
	{
	case Client::Bullet_Type::CPeashooter:
	{
		// 정면
		if (mAnimation->IsFrameJustEntered("Ex_Straight", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_Straight);

			const bool IsDirect = this->GetDirect();

			// 왼쪽을 바라보고 있을 때
			if (IsDirect == true)
			{
				CCupHead::CreatePeashooter_EX(-80.f, -10.f, 180.0f);
			}
			// 오른쪽을 바라보고 있을 때
			else if (IsDirect == false)
			{
				CCupHead::CreatePeashooter_EX(80.f, -10.f, 0.0f);
			}
		}

		if (mAnimation->IsFrameJustEntered("EX_UP", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::EX_UP);

			const bool IsDirect = this->GetDirect();

			// 왼쪽을 바라보고 있을 때
			if (IsDirect == true)
			{
				CCupHead::CreatePeashooter_EX(-20.f, 80.f, 90.0f);
			}
			// 오른쪽을 바라보고 있을 때
			else if (IsDirect == false)
			{
				CCupHead::CreatePeashooter_EX(20.f, 80.f, 90.0f);
			}
		}

		if (mAnimation->IsFrameJustEntered("Ex_DiagonalUp", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_DiagonalUp);

			const bool IsDirect = this->GetDirect();

			// 왼쪽을 바라보고 있을 때
			if (IsDirect == true)
			{
				CCupHead::CreatePeashooter_EX(-80.f, 80.f, 135.0f);
			}
			// 오른쪽을 바라보고 있을 때
			else if (IsDirect == false)
			{
				CCupHead::CreatePeashooter_EX(80.f, 80.f, 45.0f);
			}

		}

		if (mAnimation->IsFrameJustEntered("Ex_DiagonalDown", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_DiagonalDown);

			const bool IsDirect = this->GetDirect();

			// 왼쪽을 바라보고 있을 때
			if (IsDirect == true)
			{
				CCupHead::CreatePeashooter_EX(-80.f, -65.f, 220.0f);
			}
			// 오른쪽을 바라보고 있을 때
			else if (IsDirect == false)
			{
				CCupHead::CreatePeashooter_EX(80.f, -65.f, 320.0f);
			}

		}

		if (mAnimation->IsFrameJustEntered("Ex_Down", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_Down);

			const bool IsDirect = this->GetDirect();

			// 왼쪽을 바라보고 있을 때
			if (IsDirect == true)
			{
				CCupHead::CreatePeashooter_EX(-30.f, -65.f, 270.0f);
			}
			// 오른쪽을 바라보고 있을 때
			else if (IsDirect == false)
			{
				CCupHead::CreatePeashooter_EX(30.f, -65.f, 270.0f);
			}
		}
		break;
	}
	case Client::Bullet_Type::Spread:
	{
		// 정면
		if (mAnimation->IsFrameJustEntered("Ex_Straight", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_Straight);

			CCupHead::CreateSpreadRadial_EX(0.0f, 0.0f, 8, 0.0f, 360.0f, Client::ESpreadPattern::Circle);
		}

		if (mAnimation->IsFrameJustEntered("EX_UP", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::EX_UP);

			CCupHead::CreateSpreadRadial_EX(0.0f, 0.0f, 8, 0.0f, 360.0f, Client::ESpreadPattern::Circle);

		}

		if (mAnimation->IsFrameJustEntered("Ex_DiagonalUp", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_DiagonalUp);

			CCupHead::CreateSpreadRadial_EX(0.0f, 0.0f, 8, 0.0f, 360.0f, Client::ESpreadPattern::Circle);

		}

		if (mAnimation->IsFrameJustEntered("Ex_DiagonalDown", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_DiagonalDown);

			CCupHead::CreateSpreadRadial_EX(0.0f, 0.0f, 8, 0.0f, 360.0f, Client::ESpreadPattern::Circle);
		}

		if (mAnimation->IsFrameJustEntered("Ex_Down", 7))
		{
			CCupHead::CreateDust_Ex_Effect(Client::EDust_Ex_Type::Ex_Down);

			CCupHead::CreateSpreadRadial_EX(0.0f, 0.0f, 8, 0.0f, 360.0f, Client::ESpreadPattern::Circle);
		}

		break;
	}
	default:
	{

		break;
	}
	}

	
}

void CCupHead::ProcessGhostState(float DeltaTime)
{
	// 상태가 유령 상태가 아니라면,
	if (m_State != ECupHeadState::Ghost)
	{
		return;
	}

	// 컵헤드 데이터베이스 클래스에서 bIsYouDied를 활성화 한다.
	// 이것이 위젯을 켜야한다는 것을 알리는 플래그 변수
	CCupHeadGameDataBase::DataAcess.bIsYouDied = true;

	// 유령 타이머를 업데이트함.
	m_GameOverTimer.UpdateTime(DeltaTime);

	if (m_GameOverTimer.IsFinish())
	{
		// 현재 씬 가져오기
		Engine::CScene* pCurrentScene = CSceneManager::Get_Instance()->GetCurrentScene();

		Client::ELevelType::Type CurrentLevelType = static_cast<Client::ELevelType::Type>(pCurrentScene->GetSceneType());

		switch (CurrentLevelType)
		{
		case Client::ELevelType::None:
		{

			break;
		}
		case Client::ELevelType::TitleLevel:
		{

			break;
		}
		case Client::ELevelType::TutorialLevel:
		{

			break;
		}
		case Client::ELevelType::OverWorldLevel:
		{

			break;
		}
		case Client::ELevelType::FarmLevel:
		{
			// 1. Farm Level 보스 정보 초기화
			CCupHeadGameDataBase::DataAcess.bIsPotatoClear = false;
			CCupHeadGameDataBase::DataAcess.bIsOnionClear = false;
			CCupHeadGameDataBase::DataAcess.bIsCarrotClear = false;
			CCupHeadGameDataBase::DataAcess.bCFarmLevelClear = false;

			// 2. 오버월드 플레이어 위치 설정 (Farm 입구)
			CCupHeadGameDataBase::DataAcess.FCupHeadOverWorldPostion = CCupHeadGameDataBase::DataAcess.EnterFarmPlayerPos;
			break;
		}
		case Client::ELevelType::DragonLevel:
		{
			// 1. Dragon Level 보스 정보 초기화
			CCupHeadGameDataBase::DataAcess.bCDragonPhase1Clear = false;
			CCupHeadGameDataBase::DataAcess.bCDragonPhase2Clear = false;
			CCupHeadGameDataBase::DataAcess.bCDragonLevelClear = false;

			// 2. 오버월드 플레이어 위치 설정 (Dragon 입구)
			CCupHeadGameDataBase::DataAcess.FCupHeadOverWorldPostion = CCupHeadGameDataBase::DataAcess.EnterDragonPlayerPos;
			break;
		}
		case Client::ELevelType::Count:
		{

			break;
		}
		default:
		{

			break;
		}
		}

		// 3. 그리고 SceneManager를 통해서 오버월드로 씬전환을 한다.
		CSceneManager::Get_Instance()->ChangeSceneWithFade<Client::COverWorldLevel>();
	}
}

void CCupHead::SetKillPlayerOnFallBelowY(const bool& _Active)
{
	ActiveFallBelowY = _Active;
}

void CCupHead::SetKillOutOfScreenX(const bool& _Active)
{
	ActiveIsOutOfScreenX = _Active;
}

const bool& CCupHead::IsKillPlayerOnFallBelowY()
{
	return ActiveFallBelowY;
}

const bool& CCupHead::IsKillOutOfScreenScreenX()
{
	return ActiveIsOutOfScreenX;
}

void CCupHead::ProcessYPosState(const FLOAT& DeltaTime)
{
	CONST Engine::FVector3D PlayerPos = this->GetWorldPosition();
	// 현재 X좌표 유지, Y만 위쪽으로
	CONST Engine::FVector3D RespawnPos = { PlayerPos.x, 700.0f, 0.0f };

	// 화면 밖으로 떨어지면(Y),
	if (PlayerPos.y <= -400.0f)
	{
		// 치트(HP무적)가 켜져있다면, 리스폰 로직 수행
		if (CCupHeadGameDataBase::DataAcess.bCheatHPMode == true)
		{
			// 위치 재설정
			SetWorldPos(RespawnPos);

			// [핵심] 리스폰 모드 활성화 -> 천천히 떨어지게 함
			m_bIsRespawning = true;
			m_VerticalVelocity = -200.0f; // 천천히 떨어지는 속도
		}
		else if (CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == true)
		{
			return;
		}
		else
		{
			// 데미지 3을 준다.
			CCupHead::TakeDamage(3);
		}
	}
}

void CCupHead::ProcessXPosState(const FLOAT& DeltaTime)
{
	CONST Engine::FVector3D PlayerPos = this->GetWorldPosition();
	CONST Engine::FVector3D RespawnPos = { 0.0f, 700.0f, 0.0f };

	// 화면 밖으로 사라지면(X),
	if (PlayerPos.x <= -800.0f)
	{
		// 치트가 켜져있다면,
		if (mbCheat == true)
		{
			SetWorldPos(RespawnPos);
		}
		else if (CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == true)
		{
			return;
		}
		else
		{
			// 데미지 3을 준다.
			CCupHead::TakeDamage(3);
		}
	}
	
}

void CCupHead::ProcessInputPause()
{
	if (mIsInputPause != m_bPrevInputPause)
	{
		m_Scene->GetInput()->SetGroupEnable(EInputGroupType::CupHead_Field, !mIsInputPause);
		m_Scene->GetInput()->SetGroupEnable(EInputGroupType::CupHead_Field_Basic_Attack, !mIsInputPause);

		m_bPrevInputPause = mIsInputPause;
	}
}

void CCupHead::SetInputPause(bool bPause)
{
	mIsInputPause = bPause;
	// 변경된 상태를 즉시 적용
	ProcessInputPause();
}

void CCupHead::SetDoorInteractable(bool bInteractable)
{
	SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Field_Basic_Attack, !bInteractable);

	SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Field_Door_Interaction, bInteractable);
}

void CCupHead::ReBindingInput()
{
	/*
	* \brief Key Bind 연결
	*/
	{
		SCENE_KET_MGR->AddBindKey("MoveUp", VK_UP);
		SCENE_KET_MGR->AddBindKey("MoveDown", VK_DOWN);
		SCENE_KET_MGR->AddBindKey("MoveLeft", VK_LEFT);
		SCENE_KET_MGR->AddBindKey("MoveRight", VK_RIGHT);

		SCENE_KET_MGR->AddBindKey("CheatHP", VK_F1);
		SCENE_KET_MGR->AddBindKey("CheatCardStack", VK_F2);
		SCENE_KET_MGR->AddBindKey("BulletType_Change", VK_TAB);
		SCENE_KET_MGR->AddBindKey("EX_Skill", 'V');

		// 오른쪽 방향키 + Shift = 대쉬
		SCENE_KET_MGR->AddBindKey("DashRight", VK_RIGHT);
		SCENE_KET_MGR->ChangeKeyShift("DashRight", true);

		// 왼쪽 방향키 + Shift = 대쉬
		SCENE_KET_MGR->AddBindKey("DashLeft", VK_LEFT);
		SCENE_KET_MGR->ChangeKeyShift("DashLeft", true);


		SCENE_KET_MGR->AddBindKey("BasicFire", 'Z');
		SCENE_KET_MGR->AddBindKey("Interact", 'Z');

		SCENE_KET_MGR->AddBindKey("Jump", 'X');
		SCENE_KET_MGR->AddBindKey("Hold", 'C');
	}

	{
		SCENE_KET_MGR->AddKeyToGroup("MoveUp", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("MoveDown", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("MoveLeft", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("MoveRight", EInputGroupType::CupHead_Field);

		SCENE_KET_MGR->AddKeyToGroup("CheatHP", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("CheatCardStack", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("BulletType_Change", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("EX_Skill", EInputGroupType::CupHead_Field);

		SCENE_KET_MGR->AddKeyToGroup("DashRight", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("DashLeft", EInputGroupType::CupHead_Field);

		SCENE_KET_MGR->AddKeyToGroup("BasicFire", EInputGroupType::CupHead_Field_Basic_Attack);

		SCENE_KET_MGR->AddKeyToGroup("Jump", EInputGroupType::CupHead_Field);
		SCENE_KET_MGR->AddKeyToGroup("Hold", EInputGroupType::CupHead_Field);

		SCENE_KET_MGR->AddKeyToGroup("Interact", EInputGroupType::CupHead_Field_Door_Interaction);

		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Field, true);
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Field_Basic_Attack, true);
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Field_Door_Interaction, false);
	}
}
