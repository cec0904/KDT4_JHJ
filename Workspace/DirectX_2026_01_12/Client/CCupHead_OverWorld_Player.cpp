#include "pch.h"


#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CWindowWidget.h>
#include <Engine/CSceneUIManager.h>

#include "CCupHeadGameDataBase.h"
#include "CSceneManager.h"
#include "CCupHead_OverWorld_Player.h"

#include "COverWorldMoveDust.h"
// Farm Stage
#include "CFarm.h"
#include "CDragonTower.h"

#include "CTutorialLevel.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCupHead_OverWorld_Player::CCupHead_OverWorld_Player()
	: CSceneObject()
{
}

CCupHead_OverWorld_Player::CCupHead_OverWorld_Player(const CCupHead_OverWorld_Player& Prototype)
	: CSceneObject(Prototype)
{
}

CCupHead_OverWorld_Player::CCupHead_OverWorld_Player(CCupHead_OverWorld_Player&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CCupHead_OverWorld_Player::~CCupHead_OverWorld_Player()
{

}


void CCupHead_OverWorld_Player::ReBindingInput()
{
	SCENE_KET_MGR->AddBindKey("CCupHeadDown", VK_DOWN);
	SCENE_KET_MGR->AddBindKey("CCupHeadUp", VK_UP);
	SCENE_KET_MGR->AddBindKey("CCupHeadLeft", VK_LEFT);
	SCENE_KET_MGR->AddBindKey("CCupHeadRight", VK_RIGHT);
	SCENE_KET_MGR->AddBindKey("CCupHeadEventActive", 'Z');

	SCENE_KET_MGR->AddKeyToGroup("CCupHeadDown", EInputGroupType::CupHead_OverWorld);
	SCENE_KET_MGR->AddKeyToGroup("CCupHeadUp", EInputGroupType::CupHead_OverWorld);
	SCENE_KET_MGR->AddKeyToGroup("CCupHeadLeft", EInputGroupType::CupHead_OverWorld);
	SCENE_KET_MGR->AddKeyToGroup("CCupHeadRight", EInputGroupType::CupHead_OverWorld);
	SCENE_KET_MGR->AddKeyToGroup("CCupHeadEventActive", EInputGroupType::CupHead_OverWorld_PopUp);

	SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, true);

	SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld_PopUp, false);
}



BOOL CCupHead_OverWorld_Player::Init()
{
	CSceneObject::Init();
	
	// 바인딩 및 그룹 설정을 함수 하나로 통합 호출
	this->ReBindingInput();

	mRoot = CreateComponent<Engine::CSceneComponent>();
	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();
	mZButton = CreateComponent <Engine::CSpriteComponent>();

	this->mBody->SetBoxSize(FVector2D(25.f, 25.f));
	this->mBody->SetCollisionProfile("Player");
	this->mBody->SetZOrder(Engine::Z_Order::Collider);

	mSprite->SetTexture("Tex_BlueBox");
	mZButton->SetWorldScale(50.0f, 50.0f);
	mZButton->SetPivot(0.5f, 0.5f);

	SetRootComponent(mRoot);

	mRoot->AddChild(mSprite);
	mRoot->AddChild(mBody);
	mRoot->AddChild(mZButton);

	mZButton->SetTexture("Tex_ZWidget");
	mZButton->SetTint(1.0f, 1.0f, 1.0f);
	mZButton->SetOpacity(1.0f);

	mZButton->SetZOrder(Engine::Z_Order::UI);

	mZButton->SetRelativePos(0.0f, 60.0f);

	mSprite->SetWorldScale(109.f, 128.f);
	mSprite->SetZOrder(Engine::Z_Order::Player);
	mSprite->SetPivot(0.5f, 0.5f);

	mMovement = CreateComponent<Engine::CMovementComponent>();
	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(250.0f);


	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();

	// Animation
	mAnimation->AddSequence("DOWN_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("DOWN_MOVE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("UP_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("UP_MOVE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("SIDE_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("SIDE_MOVE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("DU_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("DU_MOVE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("DD_IDLE", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("DD_MOVE", 1.0f, 1.0f, true, false);

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();

		mAudio->AddSound("FootStep_05", "WorldMap_Footstep_005", false);
		mAudio->AddSound("Footstep_06", "WorldMap_Footstep_006", false);

		//mAudio->AddSound("BubbleAppear", "WorldMap_LevelSelect_BubbleDisappear", false);
		//mAudio->AddSound("BubbleDisappear", "WorldMap_LevelSelect_BubbleDisappear", false);

		//mAudio->AddSound("MenuUp", "worldmap_menu_up", false);
	}


	{
		const float fBodyWidth = 25.f;
		const float fBodyHeight = 25.f;
		const float fSensorThickness = 5.f;
		const float fSensorOffset = 2.f;

		// 1. 센서 위치(안쪽 깊이) 설정
		const float fTopInnerOffset = fSensorOffset * 0.0f;
		const float fBottomInnerOffset = fSensorOffset * 0.0f;
		const float fLeftInnerOffset = fSensorOffset * 0.0f;
		const float fRightInnerOffset = fSensorOffset * 0.0f;

		// 2. 센서 크기(너비, 높이) 설정 ---
		// Top
		const float fTopSensorWidth = 25.0f;
		const float fTopSensorHeight = fSensorThickness;
		// Bottom
		const float fBottomSensorWidth = 25.0f;
		const float fBottomSensorHeight = fSensorThickness;
		// Left
		const float fLeftSensorWidth = fSensorThickness;
		const float fLeftSensorHeight = 25.0f;
		// Right
		const float fRightSensorWidth = fSensorThickness;
		const float fRightSensorHeight = 25.0f;



		// 센서 생성 및 적용
		m_TopSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_TopSensor->SetBoxSize(fTopSensorWidth, fTopSensorHeight);
		// 개별 위치 적용
		m_TopSensor->SetRelativePos(0.f, (fBodyHeight / 2.f) - fTopInnerOffset);
		m_TopSensor->SetCollisionOverlapFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnTopSensorCollision);
		m_TopSensor->SetCollisionEndFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnTopSensorCollisionEnd);
		m_TopSensor->SetZOrder(Engine::Z_Order::Collider);
		mBody->AddChild(m_TopSensor);
		m_TopSensor->SetCollisionProfile("Sensor");


		m_BottomSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_BottomSensor->SetBoxSize(fBottomSensorWidth, fBottomSensorHeight);
		// 개별 위치 적용
		m_BottomSensor->SetRelativePos(0.f, -(fBodyHeight / 2.f) + fBottomInnerOffset);
		m_BottomSensor->SetCollisionOverlapFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnBottomSensorCollision);
		m_BottomSensor->SetCollisionEndFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnBottomSensorCollisionEnd);
		m_BottomSensor->SetZOrder(Engine::Z_Order::Collider);
		mBody->AddChild(m_BottomSensor);
		m_BottomSensor->SetCollisionProfile("Sensor");

		m_LeftSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_LeftSensor->SetBoxSize(fLeftSensorWidth, fLeftSensorHeight);
		// 개별 위치 적용
		m_LeftSensor->SetRelativePos(-(fBodyWidth / 2.f) + fLeftInnerOffset, 0.f);
		m_LeftSensor->SetCollisionOverlapFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnLeftSensorCollision);
		m_LeftSensor->SetCollisionEndFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnLeftSensorCollisionEnd);
		m_LeftSensor->SetZOrder(Engine::Z_Order::Collider);
		mBody->AddChild(m_LeftSensor);
		m_LeftSensor->SetCollisionProfile("Sensor");

		m_RightSensor = CreateComponent<Engine::CColliderOBB2D>();
		// 개별 크기 적용
		m_RightSensor->SetBoxSize(fRightSensorWidth, fRightSensorHeight);
		// 개별 위치 적용
		m_RightSensor->SetRelativePos((fBodyWidth / 2.f) - fRightInnerOffset, 0.f);
		m_RightSensor->SetCollisionOverlapFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnRightSensorCollision);
		m_RightSensor->SetCollisionEndFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::OnRightSensorCollisionEnd);
		m_RightSensor->SetZOrder(Engine::Z_Order::Collider);
		mBody->AddChild(m_RightSensor);
		m_RightSensor->SetCollisionProfile("Sensor");

		mBody->SetCollisionBeginFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::PlayerBodyCollisionBegin);
		mBody->SetCollisionOverlapFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::PlayerBodyCollisionOverLap);
		mBody->SetCollisionEndFunc<CCupHead_OverWorld_Player>(this, &CCupHead_OverWorld_Player::PlayerBodyCollisionEnd);

		mBody->SetCollisionProfile("Player");

		mZButton->SetEnable(false);
	}

	// 초기 상태
	this->SetIsDownIdle(true);

	return TRUE;
}

BOOL CCupHead_OverWorld_Player::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CCupHead_OverWorld_Player::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	CCupHead_OverWorld_Player::ProcessInput();

	CCupHead_OverWorld_Player::ProcessMovement();

	CCupHead_OverWorld_Player::ProcessFlip();

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	CCupHead_OverWorld_Player::UpdateFlip();
	CCupHead_OverWorld_Player::MoveDustUpdate(DeltaTime);

	const EOverWorldCupHeadState nextState = CCupHead_OverWorld_Player::ComputeState();
	CCupHead_OverWorld_Player::ApplyState(nextState);

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CCupHead_OverWorld_Player::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	if (Engine::CImGui::Get_Instance()->GetRunImGui() == TRUE)
	{
		ImGui::Begin("Player Info");
		ImGui::Text("Player Pos : x : %.2f, y : %.2f", mRoot->GetWorldPosition().x, mRoot->GetWorldPosition().y);
		ImGui::Text("Current State: %d", static_cast<int>(m_State));
		ImGui::End();
	}
#endif

	return S_OK;
}


CCupHead_OverWorld_Player* CCupHead_OverWorld_Player::Clone()
{
	return new CCupHead_OverWorld_Player(*this);
}

// 입력 처리
void CCupHead_OverWorld_Player::ProcessInput()
{
	SCENE_KET_MGR->IsPress("CCupHeadDown") ? SetIsDirectDown(true) : SetIsDirectDown(false);
	SCENE_KET_MGR->IsPress("CCupHeadUp") ? SetIsDirectUp(true) : SetIsDirectUp(false);
	SCENE_KET_MGR->IsPress("CCupHeadLeft") ? SetIsDirectLeft(true) : SetIsDirectLeft(false);
	SCENE_KET_MGR->IsPress("CCupHeadRight") ? SetIsDirectRight(true) : SetIsDirectRight(false);
}

void CCupHead_OverWorld_Player::ProcessMovement()
{
	FVector3D MoveDirection = FVector3D::Zero;

	if (GetIsDirectUp())
	{
		MoveDirection.y = 1.f;
	}
	else if (GetIsDirectDown())
	{
		MoveDirection.y = -1.f;
	}

	if (GetIsDirectLeft())
	{
		MoveDirection.x = -1.f;
	}
	else if (GetIsDirectRight())
	{
		MoveDirection.x = 1.f;
	}

	// (센서)충돌 정보를 사용하여 이동 방향 벡터를 정한다.
	if ((m_bIsBlockedUp && MoveDirection.y > 0.f) || (m_bIsBlockedDown && MoveDirection.y < 0.f))
	{
		MoveDirection.y = 0.f;
	}
	if ((m_bIsBlockedRight && MoveDirection.x > 0.f) || (m_bIsBlockedLeft && MoveDirection.x < 0.f))
	{
		MoveDirection.x = 0.f;
	}

	// 3. 최종적으로 조정된 벡터로 이동을 적용합니다.
	if (MoveDirection.Length() > 0.f)
	{
		mMovement->AddMove(MoveDirection);
	}

	// 애니메이션 상태 결정
	SetIsDownIdle(false);
	SetIsUpIdle(false);
	SetIsSideIdle(false);
	SetIsDUIdle(false);
	SetIsDDIdle(false);
	SetIsDownMove(false);
	SetIsUpMove(false);
	SetIsSideMove(false);
	SetIsDUMove(false);
	SetIsDDMove(false);

	// 이동량이 있어?
	const bool bIsMoving = MoveDirection.Length() > 0.f;

	CCupHead_OverWorld_Player::SetTryingToMove(bIsMoving);

	// 수평이동 중이야?
	const bool bHasHorizontalInput = GetIsDirectLeft() || GetIsDirectRight();
	// 수직 이동 중이야?
	const bool bHasVerticalInput = GetIsDirectUp() || GetIsDirectDown();

	if (bIsMoving)
	{
		// 대각선 이동 (수평이동, 수직이동 중이야?)
		if (bHasHorizontalInput && bHasVerticalInput)
		{
			// 드리고 컵헤드 업?
			if (GetIsDirectUp())
			{
				// 그러면 대각선 위 이동
				SetIsDUMove(true);
				SetIsDUIdle(true); 
			}
			// GetIsDirectDown();
			else 
			{
				// 대각선 아래 이동
				
				SetIsDDMove(true);
				SetIsDDIdle(true); 
			}
		}
		// 수직 이동
		else if (bHasVerticalInput)
		{
			// 업(?)
			if (GetIsDirectUp())
			{
				// 그러면 위로 이동
				SetIsUpMove(true);
			}
			else
			{
				// 아니면 아래 이동
				SetIsDownMove(true);
			}
		}
		// 수평 이동
		else if (bHasHorizontalInput)
		{
			// 무조건 좌우
			SetIsSideMove(true);
		}
	}

	// 마지막 입력을 기준으로 Idle 설정
	// bIsMoving이 false일때,
	if (!bIsMoving)
	{
		if (bHasHorizontalInput && bHasVerticalInput)
		{
			if (GetIsDirectUp())
			{
				SetIsDUIdle(true);
			}
			else
			{
				SetIsDDIdle(true);
			}
		}
		else if (bHasVerticalInput)
		{
			if (GetIsDirectUp())
			{
				SetIsUpIdle(true);
			}
			else
			{
				SetIsDownIdle(true);
			}
		}
		else if (bHasHorizontalInput)
		{
			SetIsSideIdle(true);
		}
		// 아무 입력도 없을 때
		else 
		{
			switch (m_State)
			{
			case EOverWorldCupHeadState::UP_MOVE:
			case EOverWorldCupHeadState::UP_IDEL:
			{
				SetIsUpIdle(true);
				break;
			}
			case EOverWorldCupHeadState::SIDE_MOVE:
			case EOverWorldCupHeadState::SIDE_IDLE:
			{
				SetIsSideIdle(true);
				break;
			}
			case EOverWorldCupHeadState::DU_MOVE:
			case EOverWorldCupHeadState::DU_IDLE:
			{
				SetIsDUIdle(true);
				break;
			}
			case EOverWorldCupHeadState::DD_MOVE:
			case EOverWorldCupHeadState::DD_IDLE:
			{
				SetIsDDIdle(true);
				break;
			}
			case EOverWorldCupHeadState::DOWN_MOVE:
			case EOverWorldCupHeadState::DOWN_IDLE:
			{
				
				SetIsDownIdle(true);
				break;
			}
			}
		}
	}
}

void CCupHead_OverWorld_Player::ProcessFlip()
{
	if (this->GetIsDirectRight() && !this->GetIsDirectLeft())
	{
		this->SetDirect(false);
	}
	else if (this->GetIsDirectLeft() && !this->GetIsDirectRight())
	{
		this->SetDirect(true);
	}
}

void CCupHead_OverWorld_Player::UpdateFlip()
{
	if (!this->GetDirect())
	{
		mSprite->SetFlip(false);
	}
	else if (this->GetDirect())
	{
		mSprite->SetFlip(true);
	}
}

EOverWorldCupHeadState CCupHead_OverWorld_Player::ComputeState()
{
	// ProcessMovement에서 설정된 것을 기반으로 결정.
	if (GetIsDUMove())
	{

		return EOverWorldCupHeadState::DU_MOVE;
	}

	if (GetIsDDMove())
	{

		return EOverWorldCupHeadState::DD_MOVE;
	}

	if (GetIsUpMove())
	{

		return EOverWorldCupHeadState::UP_MOVE;
	}

	if (GetIsDownMove())
	{

		return EOverWorldCupHeadState::DOWN_MOVE;
	}
	if (GetIsSideMove())
	{

		return EOverWorldCupHeadState::SIDE_MOVE;
	}

	if (GetIsDUIdle())
	{

		return EOverWorldCupHeadState::DU_IDLE;
	}
	if (GetIsDDIdle())
	{

		return EOverWorldCupHeadState::DD_IDLE;
	}
	if (GetIsUpIdle())
	{

		return EOverWorldCupHeadState::UP_IDEL;
	}
	if (GetIsSideIdle())
	{

		return EOverWorldCupHeadState::SIDE_IDLE;
	}

	// 다 해당하지 않으면 기본상태
	return EOverWorldCupHeadState::DOWN_IDLE;
}

void CCupHead_OverWorld_Player::ApplyState(EOverWorldCupHeadState state)
{
	if (m_State == state)
	{
		return;
	}

	m_PrevState = m_State;
	m_State = state;

	// 분기
	switch (state)
	{
	case EOverWorldCupHeadState::DOWN_IDLE:
	{
		mAnimation->ChangeAnimation("DOWN_IDLE");
		break;
	}
	case EOverWorldCupHeadState::DOWN_MOVE:
	{
		mAnimation->ChangeAnimation("DOWN_MOVE");
		break;
	}
	case EOverWorldCupHeadState::UP_IDEL:
	{
		mAnimation->ChangeAnimation("UP_IDLE");
		break;
	}
	case EOverWorldCupHeadState::UP_MOVE:
	{
		mAnimation->ChangeAnimation("UP_MOVE");
		break;
	}
	case EOverWorldCupHeadState::SIDE_IDLE:
	{
		mAnimation->ChangeAnimation("SIDE_IDLE");
		break;
	}
	case EOverWorldCupHeadState::SIDE_MOVE:
	{
		mAnimation->ChangeAnimation("SIDE_MOVE");
		break;
	}
	case EOverWorldCupHeadState::DU_IDLE:
	{
		mAnimation->ChangeAnimation("DU_IDLE");
		break;
	}
	case EOverWorldCupHeadState::DU_MOVE:
	{
		mAnimation->ChangeAnimation("DU_MOVE");
		break;
	}
	case EOverWorldCupHeadState::DD_IDLE:
	{
		mAnimation->ChangeAnimation("DD_IDLE");
		break;
	}
	case EOverWorldCupHeadState::DD_MOVE:
	{
		mAnimation->ChangeAnimation("DD_MOVE");
		break;
	}
	}
}


#pragma region Collision Callbacks
void CCupHead_OverWorld_Player::OnTopSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision 
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedUp = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;
}

void CCupHead_OverWorld_Player::OnTopSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedUp = FALSE;
	}
}

void CCupHead_OverWorld_Player::OnBottomSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedDown = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;
}

void CCupHead_OverWorld_Player::OnBottomSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision 
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedDown = FALSE;
	}
}

void CCupHead_OverWorld_Player::OnLeftSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedLeft = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;
}

void CCupHead_OverWorld_Player::OnLeftSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision 
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedLeft = FALSE;
	}
}

void CCupHead_OverWorld_Player::OnRightSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision 
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedRight = TRUE;
	}

	//std::cout << "[" << (INT)Dest->GetProfile()->mChannel << "]" << Dest->GetProfile()->mName << Dest->GetProfile()->mInteraction << std::endl;
}
void CCupHead_OverWorld_Player::OnRightSensorCollisionEnd(Engine::CColliderBase* Dest)
{
	//if (Dest->GetProfile()->mName == "PixelCollision" || Dest->GetProfile()->mName == "STATIC_OBJECT")
	if (Dest->GetProfile()->mChannel == ECollisionChannel::PixelCollision 
		|| Dest->GetProfile()->mChannel == ECollisionChannel::StaticObject)
	{
		m_bIsBlockedRight = FALSE;
	}


}


void CCupHead_OverWorld_Player::PlayerBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Farm 
		&& Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
	{
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld_PopUp, true);

		//CCupHead_OverWorld_Player::ZButton_AppearSoundOn(true);
	}

	if (Dest->GetProfile()->mChannel == ECollisionChannel::DragonTower
		&& Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
	{
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld_PopUp, true);

		//CCupHead_OverWorld_Player::ZButton_AppearSoundOn(true);
	}
}

void CCupHead_OverWorld_Player::PlayerBodyCollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Farm && Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
	{
		mZButton->SetEnable(true);
	

		CFarm* pDynamicFarmPtr = dynamic_cast<CFarm*>(Dest->GetOwner());

		if (!pDynamicFarmPtr)
		{
			ERR_MSG_BOX("CFarm NULLPtr");
		}

		if (SCENE_KET_MGR->IsPress("CCupHeadEventActive", EInputGroupType::CupHead_OverWorld) 
			&& Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
		{
			// 팝업을 키고,
			pDynamicFarmPtr->SetIsPopUpActive(true);
			pDynamicFarmPtr->SetIsKeyInputActive(true);

			// 여기서 Enter 그룹을 켜지 않습니다. (키 뗄 때 켤 예정)
			// SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, true);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Exit, true);

			// 플레이어 이동 막기
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, false);

			// 플레이어를 비활성화
			//this->SetEnable(false)

			if (CCupHeadGameDataBase::DataAcess.bIsMenuUpSound == false)
			{
				//CCupHead_OverWorld_Player::TheRootPack_Menu_Up_SoundOn(true);
				CCupHeadGameDataBase::DataAcess.bIsMenuUpSound = true;

			}
		}
	}

	// CDragon Tower
	if (Dest->GetProfile()->mChannel == ECollisionChannel::DragonTower
		&& Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
	{
		mZButton->SetEnable(true);

		CDragonTower* pDynamicDragonTowerPtr = dynamic_cast<CDragonTower*>(Dest->GetOwner());

		if (!pDynamicDragonTowerPtr)
		{
			ERR_MSG_BOX("CFarm NULLPtr");
		}

		if (SCENE_KET_MGR->IsPress("CCupHeadEventActive", EInputGroupType::CupHead_OverWorld) 
			&& Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
		{
			// 팝업을 키고,
			pDynamicDragonTowerPtr->SetIsPopUpActive(true);
			pDynamicDragonTowerPtr->SetIsKeyInputActive(true);

			// 여기서 Enter 그룹을 켜지 않습니다. (키 뗄 때 켤 예정)
			//SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Enter, true);
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_Level_Exit, true);

			// 플레이어 이동 막기
			SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, false);

			// 플레이어를 비활성화
			//this->SetEnable(false);

			if (CCupHeadGameDataBase::DataAcess.bIsMenuUpSound == false)
			{
				//CCupHead_OverWorld_Player::TheRootPack_Menu_Up_SoundOn(true);
				CCupHeadGameDataBase::DataAcess.bIsMenuUpSound = true;

			}

			
		}
	}
}

void CCupHead_OverWorld_Player::PlayerBodyCollisionEnd(Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Farm
		&& Client::CCupHeadGameDataBase::DataAcess.bCFarmLevelClear == false)
	{
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld_PopUp, false);

		//CCupHead_OverWorld_Player::ZButton_DisappearSoundOn(true);
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, true);
	}


	if (Dest->GetProfile()->mChannel == ECollisionChannel::DragonTower
		&& Client::CCupHeadGameDataBase::DataAcess.bCDragonLevelClear == false)
	{
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld_PopUp, false);

		//CCupHead_OverWorld_Player::ZButton_DisappearSoundOn(true);
		SCENE_KET_MGR->SetGroupEnable(EInputGroupType::CupHead_OverWorld, true);
	}


	mZButton->SetEnable(false);
}

void CCupHead_OverWorld_Player::SetTryingToMove(const bool& _Active)
{
	bIsTryingToMove = _Active;
}

const bool& CCupHead_OverWorld_Player::GetTryingToMove()
{
	return bIsTryingToMove;
}

void CCupHead_OverWorld_Player::CreateMoveDust()
{
	// 먼지 이펙트 생성
	COverWorldMoveDust* OverWorldMoveDust = m_Scene->CreateObj<COverWorldMoveDust>("OverWorldMoveDust");
	OverWorldMoveDust->SetName("OverWorldMoveDust");
	OverWorldMoveDust->SetZOrder(Engine::Z_Order::BackEffect);

	// 랜덤 타입 결정
	// 위치 설정 (플레이어 발밑)
	FVector3D playerPos = mRoot->GetWorldPosition();
	playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	OverWorldMoveDust->SetStartPostion(playerPos);

	//std::cout << "생성중" << std::endl;

	// 방향 설정
	OverWorldMoveDust->SetFlip(GetDirect());
}

void CCupHead_OverWorld_Player::MoveDustUpdate(float DeltaTime)
{
	// 이동 먼지 이펙트 처리
	if (bIsTryingToMove)
	{
		m_MoveTime += DeltaTime;
		if (m_MoveTime >= m_MoveDustInterval)
		{
			m_MoveTime = 0.f;
			CreateMoveDust();
			CCupHead_OverWorld_Player::WorldMap_FootstepSoundOn(true);
		}
	}
	else
	{
		m_MoveTime = 0.f;
	}
}
void CCupHead_OverWorld_Player::WorldMap_FootstepSoundOn(const bool& _SoundOn)
{
	int iRnadomCount = CGameEngineRandom::MainRandom.RandomInt(5, 6);

	if (5 == iRnadomCount)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		//ASSET_MGR->GetSoundManager()->PlayOneShot("WorldMap_Footstep_005");
		mAudio->Play("Footstep_05");
	}
	else if (6 == iRnadomCount)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		//ASSET_MGR->GetSoundManager()->PlayOneShot("WorldMap_Footstep_006");
		mAudio->Play("Footstep_06");
	}
}
#pragma endregion