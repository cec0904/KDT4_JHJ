#include "pch.h"
#include <Engine/Engine_Macro.h>
#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CPauseSystem.h>

#include "CCloudPlatform.h"

#include "CCupHead.h"


void CCupHead::UpdateGravity(FLOAT DeltaTime)
{
	// 플랫폼 이동 로직을 최상단으로 이동
	// EX 스킬 사용 중(m_bIsUsingEX)일 때 아래에서 return 되어버리면
	// 플랫폼 이동 로직이 실행되지 않아 캐릭터가 제자리에 멈추는 문제를 해결합니다.
	if (m_bIsGrounded && m_CurrentPlatform)
	{
		// 플랫폼이 CCloudPlatform 타입인지 확인
		Client::CCloudPlatform* cloud = dynamic_cast<Client::CCloudPlatform*>(m_CurrentPlatform);
		if (cloud && cloud->mIsMoving)
		{
			// 플랫폼 속도만큼 플레이어도 이동
			AddRelativePos(cloud->mVelocity * DeltaTime);
		}
	}

	// EX 스킬 사용 중이면 중력 무시
	if (m_bIsUsingEX)
	{
		m_VerticalVelocity = 0.0f;
		return;
	}

	// 리스폰 중(천천히 낙하) 로직
	if (m_bIsRespawning)
	{
		// 땅(구름)에 닿았는지 확인
		if (m_bIsGrounded)
		{
			// 땅에 닿았으면 리스폰 모드 해제 -> 정상 중력 복귀
			m_bIsRespawning = false;
			m_VerticalVelocity = 0.0f;

			CCupHead::Land_SoundOn(true);
		}
		else
		{
			// 공중에 있다면 천천히 일정한 속도로 하강
			m_VerticalVelocity = CCupHeadGameDataBase::DataAcess.RESPAWN_FALL_SPEED;

			// 위치 적용
			FVector3D currentPos = mRoot->GetWorldPosition();
			currentPos.y += m_VerticalVelocity * DeltaTime;
			mRoot->SetWorldPos(currentPos);

			// 중력 가속도 로직을 건너뜀
			return;
		}
	}

	// 상태가 유령 상태일 경우 중력 무시하고, 위로 상승
	if (m_State == ECupHeadState::Ghost)
	{
		// 중력 가속도 초기화
		m_VerticalVelocity = 0.0f;

		Engine::FVector3D CurrentPos = mRoot->GetWorldPosition();
		CurrentPos.y += CCupHeadGameDataBase::DataAcess.GHOST_RISE_SPEED * DeltaTime;
		mRoot->SetWorldPos(CurrentPos);

		// 이 아래의 로직은 중력계산 로직이므로, 건너뛴다.(리턴)
		return;
	}

	// 공중 대쉬 중이면, 중력 무시
	if (m_bIsAirDashing)
	{
		m_VerticalVelocity = 0.0f;  // 수직 속도를 0으로 고정
		return;  // 중력 계산 건너뛰기
	}

	ECupHeadState CurrentState = GetCurrentState();
	ECupHeadState PrebState = GetPreveState();

	// 01. 땅에 있다면
	if (m_bIsGrounded && m_bIsBlockedDown == TRUE)
	{
		if (CurrentState != ECupHeadState::Fall && m_bOnceJumpDust == true)
		{
			CreateJumpDust();
			CCupHead::Land_SoundOn(true);
			m_bOnceJumpDust = false;
		}

		m_VerticalVelocity = 0.0f;
		m_JumpHoldTimer = 0.0f;
	}
	// 02. 공중이라면
	else
	{
		// 공중이야? 그리고 현재상태가 FALL이야?
		if (CurrentState == ECupHeadState::Fall)
		{
			m_bOnceJumpDust = true;
		}

		// 점프 중이라면 타이머 무조건 증가
		if (m_bIsJumping)
		{
			m_JumpHoldTimer += DeltaTime;
		}

		// 03. 키를 누르고 있어? 그리고 0.2초야?
		if (m_bJumpPressed && m_bIsJumping && m_JumpHoldTimer <= m_MaxJumpHoldTime)
		{
			m_VerticalVelocity += m_JumpHoldAcceleration * DeltaTime;
		}
		// 04. 키를 뗏어?
		else if (!m_bJumpPressed && m_bIsJumping && m_VerticalVelocity > 0.0f)
		{
			// 상승 속도를 절반으로 줄여 더 빨리 떨어지게 함
			m_VerticalVelocity *= 0.5f;
			// 추가 상승 상태 종료
			m_bIsJumping = FALSE;
		}

		// 중력
		if (m_VerticalVelocity >= m_MaxFallSpeed)
		{
			m_VerticalVelocity += m_Gravity * DeltaTime;
		}
	}

	// 05. 천장에 부딪혔다면
	if (m_bIsBlockedUp && m_VerticalVelocity > 0.0f)
	{
		m_VerticalVelocity = 0.0f;
		m_bIsJumping = FALSE;
		m_JumpHoldTimer = 0.0f;
	}

	// 06. 수직 이동 적용
	if (m_VerticalVelocity != 0.0f)
	{
		FVector3D currentPos = mRoot->GetWorldPosition();
		currentPos.y += m_VerticalVelocity * DeltaTime;
		mRoot->SetWorldPos(currentPos);
	}

	// (기존에 있던 플랫폼 이동 로직 제거됨 - 위로 이동)

}



void CCupHead::UpdateDirect(float DeltaTime)
{
	if (m_bIsUsingEX)
	{
		return;
	}

	if (true == this->GetDirect())
	{
		mSprite->SetFlip(true);
	}
	else if (false == this->GetDirect())
	{
		mSprite->SetFlip(false);
	}
}

// 현재 입력 플래그들을 조합하여 가장 우선순위가 높은 상태를 결정.
ECupHeadState CCupHead::ComputeState()
{
	// 현재 모든 입력 플래그를 가져옵니다.
	const bool up = this->GetUp();
	const bool duck = this->GetDuck();
	const bool ducking = this->GetDucking();
	const bool shooting = this->GetShooting();
	const bool isTryingToMove = (this->GetRight() || this->GetLeft());
	const bool isDashing = this->GetIsDashing();  // 애니메이션 플래그만 확인

	const bool isParry = this->GetIsParry();

	const bool isTryingToMoveDiagonallyUp = isTryingToMove && up;
	const bool isTryingToMoveDiagonallyDown = (isTryingToMove && duck) || (isTryingToMove && ducking);

	mTryingToMoveDiagonallyUp = isTryingToMoveDiagonallyUp;
	mTryingToMoveDiagonallyDown = isTryingToMoveDiagonallyDown;

	const bool isTryingToMoveRight = this->GetRight();
	const bool isTryingToMoveLeft = this->GetLeft();

	const bool isGrounded = this->GetIsGrounded();
	const bool isHeld = this->GetIsHeld();

	// 0. EX 스킬 사용 중이면, 결정된 EX 상태를 계속 유지
	if (m_bIsUsingEX)
	{
		return m_CurrentEXState;
	}

	// 1. CCupHead의 체력이 0 이하라면, 무조건 Ghost 상태를 반환함.
	if (iPlayerHP <= 0)
	{
		return ECupHeadState::Ghost;
	}


	// 2. BossLevel에 들어갈 때, "mIsIntroAnimation"이 true 라면, Intro_Animation을 반환
	if (mIsIntroAnimation == true)
	{
		return ECupHeadState::Intro_Animation;
	}

	// 3. 포탈을 할 수 있는 상태, 'Z'키가 눌렸을 때
	if (m_bIsPortal == true)
	{
	
		return ECupHeadState::Potal;
		
	}

	// 4. 피격 상태 (조작 불가, 애니메이션 끝날 때까지 유지)
	if (m_State == ECupHeadState::Hit)
	{
		if (!mAnimation->IsAnimationEnd())
		{
			return ECupHeadState::Hit;
		}
		// 4-1. Hit 애니메이션이 끝난다면, 아래 로직으로 넘어가서 수행함.
	}


	// 0. 대쉬 중인가? (최우선) - 벽에 막혀도 애니메이션은 계속 재생
	if (isDashing)
	{
		if (isGrounded)
		{
			return ECupHeadState::Bottom_Dash; // 지상 대쉬
		}
		else
		{
			return ECupHeadState::Air_Dash; // 공중 대쉬
		}
	}

	// 패리 상태는 다른 모든 상태보다 우선합니다.
	if (isParry)
	{
		return ECupHeadState::Parry_Pink;
	}

	//	1. 공중에 있는가? (점프/낙하)
	if (!isGrounded)
	{
		if (m_VerticalVelocity > 0.0f)
		{
			// 상승 중 = Jump
			return ECupHeadState::Jump;
		}
		else
		{
			// 하강 중 = Fall
			return ECupHeadState::Fall;
		}
	}

	// 우선순위가 높은 상태부터 순서대로 확인합니다.
	// 1. 앉는 동작 중인가? (가장 높은 우선순위)
	if (true == ducking)
	{
		// 아래 대각선이 아니며, 아래를 보고 있고, 홀드 중이다.
		if (false == isTryingToMoveDiagonallyDown && true == isHeld && false == up && false == shooting)
		{
			return ECupHeadState::Holding_Down;
		}

		// 아래를 보고 있고, 대각선 아래 중이며, 홀딩 키를 누르고 있다.
		if (true == isTryingToMoveDiagonallyDown && true == isHeld && false == up && false == shooting)
		{
			return ECupHeadState::Holding_DiagonalDown;
		}
		// 홀딩 중이 아니다
		if (true == isTryingToMoveDiagonallyDown && false == isHeld && false == up)
		{
			
			return ECupHeadState::Duck;
		}
	}

	// 2. 앉아 있는 상태인가?
	if (true == duck)
	{
		// 아래 대각선이 아니며, 아래를 보고 있고, 홀드 중이다.
		if (false == isTryingToMoveDiagonallyDown && true == isHeld && false == up && false == shooting)
		{
			return ECupHeadState::Holding_Down;
		}

		// ===== 추가: 앉아서 쏘기 (좌우 이동 포함) =====
		if (true == shooting && false == up && false == isHeld)
		{
			// 앉아서 쏘기 (좌우 이동 여부와 무관)
			return ECupHeadState::DuckShoot;
		}

		// 아래를 보고 있고, 홀딩키를 누르고 있다.
		if (true == isHeld && false == up && false == isTryingToMoveDiagonallyDown && shooting == false)
		{
			return ECupHeadState::Holding_Down;
		}

		// 아래를 보고 있고, 대각선 아래 중이며, 홀딩 키를 누르고 있다.
		if (true == isTryingToMoveDiagonallyDown && true == isHeld && false == up && shooting == false)
		{
			return ECupHeadState::Holding_DiagonalDown;
		}

		// 홀딩 중이 아니다
		if (true == isTryingToMoveDiagonallyDown && false == isHeld && shooting == false)
		{
			// 앉아서 대기
			return ECupHeadState::DuckIdle;
		}

		// 아래를 보고 있고, 홀딩키를 누르고 있지 않다.
		if (false == isHeld && false == up && false == isTryingToMoveDiagonallyDown && shooting == false)
		{
			// 앉아서 대기
			return ECupHeadState::DuckIdle;
		}
	}

	// 3. 쏘는 중인가 ?
	if (true == shooting)
	{
		// 대각선이면서(위) 홀딩키를 누르고 있는가?
		if (true == isTryingToMoveDiagonallyUp && true == isHeld)
		{
			return ECupHeadState::Holding_DiagonalUp_Shoot;
		}

		// 대각선(위) 중인가?
		if (true == isTryingToMoveDiagonallyUp && false == isHeld)
		{
			// 대각선 위로 쏘며 달리기
			return ECupHeadState::RunDiagUpShoot;
		}

		// 대각선 중인가?
		if (true == isTryingToMoveDiagonallyDown && true == isHeld)
		{
			// 대각선 아래로(홀딩) 슛팅
			return ECupHeadState::Holding_DiagonalDown_Shoot;
		}

		// 위를 보면서 홀딩 키를 누르고 있나?
		if (true == up && true == isHeld)
		{
			// 대각선 위로 쏘며 달리기
			return ECupHeadState::Holding_Up_Shoot;
		}

		// 위를 보고 있는가?
		if (true == up && false == isHeld)
		{
			return ECupHeadState::ShootUp; // 위로 쏘기
		}

		if (false == up && true == isHeld && false == isTryingToMoveDiagonallyDown && false == isTryingToMoveDiagonallyUp && true == duck && true == ducking)
		{
			return ECupHeadState::Holding_Down_Shoot;
		}

		// 이동 중인가?
		if (true == isTryingToMove && false == isHeld)
		{
			return ECupHeadState::RunShoot;
		}

		return ECupHeadState::ShootStraight; // 정면으로 쏘기
	}

	// 4. 위를 보고 있는가?
	if (true == up)
	{
		// 대각선 중이고, 홀딩 키를 안눓렀다.
		if (true == isTryingToMoveDiagonallyUp && false == isHeld)
		{
			return ECupHeadState::RunDiagUpShoot;
		}

		// 위를 보고 있고, 홀딩 키를 안눌렀다.
		if (false == isHeld)
		{
			return ECupHeadState::Up;
		}

		// 위를 보고 있고,  그리고 대각선 중이 아니며. 홀딩 키를 누르고 있다.
		if (false == isTryingToMoveDiagonallyUp && true == isHeld)
		{
			return ECupHeadState::Holding_Up;
		}

		// 위를 보고 있고, 대각선 중이며, 홀딩 키를 누르고 있다.
		if (true == isTryingToMoveDiagonallyUp && true == isHeld)
		{
			return ECupHeadState::Holding_DiagonalUp;
		}
	}

	// 5. 이동하려고 하며, 홀딩 상태가 아닌가?
	if (true == isTryingToMove && false == isHeld)
	{
		return ECupHeadState::Run;
	}

	if (true == isTryingToMove && true == isHeld)
	{
		if (SCENE_KET_MGR->IsPress("MoveRight"))
		{
			return ECupHeadState::Holding_Shoot;
		}

		if (SCENE_KET_MGR->IsPress("MoveLeft"))
		{
			return ECupHeadState::Holding_Shoot;
		}
	}

	// 6. 모든 조건이 아니라면 기본 상태.

	if (SCENE_KET_MGR->IsPress("BasicFire") == false)
	{
		return ECupHeadState::Idle;
	}

	if (mIsIntroAnimation == false)
	{
		// 체크 체크
		return ECupHeadState::Idle;
	}

	//return ECupHeadState::None;
	return ECupHeadState::Idle;
}

/**
 * \brief 결정된 상태에 따라 실제 애니메이션을 변경하고, 필요한 속성을 설정합니다.
 */
void CCupHead::ApplyState(ECupHeadState state)
{
	// 이전 프레임과 상태가 동일하면 불필요한 변경을 막기.
	/*if (m_State == state)
	{

		return;
	}*/

	// 상태가 변경되었으므로, 현재 상태를 기록.
	m_PrevState = m_State;
	m_State = state;

	// Duck이 아닌 경우
	if (state != ECupHeadState::DuckIdle && state != ECupHeadState::Duck && state != ECupHeadState::DuckShoot)
	{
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


			// 개별 크기 적용
			m_TopSensor->SetBoxSize(fTopSensorWidth, fTopSensorHeight);
			// 개별 위치 적용
			m_TopSensor->SetRelativePos(0.f, (fBodyHeight / 2.f) - fTopInnerOffset);

			// 개별 크기 적용
			m_BottomSensor->SetBoxSize(fBottomSensorWidth, fBottomSensorHeight);
			// 개별 위치 적용
			m_BottomSensor->SetRelativePos(0.f, -(fBodyHeight / 2.f) + fBottomInnerOffset);


			// 개별 크기 적용
			m_LeftSensor->SetBoxSize(fLeftSensorWidth, fLeftSensorHeight);
			// 개별 위치 적용
			m_LeftSensor->SetRelativePos(-(fBodyWidth / 2.f) + fLeftInnerOffset, 0.f);

			// 개별 크기 적용
			m_RightSensor->SetBoxSize(fRightSensorWidth, fRightSensorHeight);
			// 개별 위치 적용
			m_RightSensor->SetRelativePos((fBodyWidth / 2.f) - fRightInnerOffset, 0.f);

	
			mBody->SetBoxSize(80.0f, 80.0f);
			mBody->SetRelativePos(0.0f, 0.0f); // 원래 위치로 복구
		}
	}
	// 그외 즉 Duck 등등
	else
	{
		{
			const float fBodyWidth = 100.f;
			const float fBodyHeight = 150.f;
			const float fSensorThickness = 5.f;
			const float fSensorOffset = 2.f;

			// 1. 센서 위치(안쪽 깊이) 설정
			const float fTopInnerOffset = fSensorOffset * 20.0f;
			const float fBottomInnerOffset = fSensorOffset * 20.0f;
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
			const float fLeftSensorHeight = 50.0f;
			// Right
			const float fRightSensorWidth = fSensorThickness;
			const float fRightSensorHeight = 50.0f;


			// 개별 크기 적용
			m_TopSensor->SetBoxSize(fTopSensorWidth, fTopSensorHeight);
			// 개별 위치 적용
			m_TopSensor->SetRelativePos(0.f, (fBodyHeight / 2.f) - fTopInnerOffset);

			// 개별 크기 적용
			m_BottomSensor->SetBoxSize(fBottomSensorWidth, fBottomSensorHeight);
			// 개별 위치 적용
			m_BottomSensor->SetRelativePos(0.f, -(fBodyHeight / 2.f) + fBottomInnerOffset);

			// 개별 크기 적용
			m_LeftSensor->SetBoxSize(fLeftSensorWidth, fLeftSensorHeight);
			// 개별 위치 적용
			m_LeftSensor->SetRelativePos(-(fBodyWidth / 2.f) + fLeftInnerOffset, 0.f);

			// 개별 크기 적용
			m_RightSensor->SetBoxSize(fRightSensorWidth, fRightSensorHeight);
			// 개별 위치 적용
			m_RightSensor->SetRelativePos((fBodyWidth / 2.f) - fRightInnerOffset, 0.f);


			mBody->SetBoxSize(80.0f, 40.0f);
			mBody->SetRelativePos(0.0f, -40.0f);
		}		
	}

	switch (state)
	{
	case ECupHeadState::Idle:
	{
		mAnimation->ChangeAnimation("Ground_Idle");
		//mBody->SetBoxSize(100.0f, 150.0f);
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}

	case ECupHeadState::Run:
	{
		mAnimation->ChangeAnimation("Run_Normal");
		//mBody->SetBoxSize(100.0f, 150.0f);
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}
	case ECupHeadState::Jump:
	{
		mAnimation->ChangeAnimation("Jump");
		//mBody->SetBoxSize(80.0f, 80.0f);
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}
	case ECupHeadState::Fall:
	{
		mAnimation->ChangeAnimation("Fall");
		//mBody->SetBoxSize(80.0f, 80.0f);
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}

	case ECupHeadState::Up:
	{
		mAnimation->ChangeAnimation("Normal_Up");
		//mBody->SetBoxSize(100.0f, 150.0f);
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}

	case ECupHeadState::DuckIdle:
	{
		mAnimation->ChangeAnimation("Ground_Duck_Idle");
		// 앉고나서, Idle 콜라이더 크기 설정
		// mBody->SetBoxSize(100.0f, 100.0f); 
		mSprite->SetWorldScale(165.f, 220.f);  // 150 * 1.1, 200 * 1.1

		break;
	}
	case ECupHeadState::Duck:
	{
		mAnimation->ChangeAnimation("Ground_Duck");
		// 앉는 애니메이션 콜라이더 크기 설정
		//mBody->SetBoxSize(100.0f, 100.0f);
		mSprite->SetWorldScale(165.f, 220.f);  // 150 * 1.1, 200 * 1.1

		break;
	}

	case ECupHeadState::RunDiagUpShoot:
	{
		mAnimation->ChangeAnimation("Run_Shooting_DiagonalUp");
		//mBody->SetBoxSize(100.0f, 150.0f);

		break;
	}
	case ECupHeadState::ShootStraight:
	{
		mAnimation->ChangeAnimation("Hold_Shoot_Straight");
		//mBody->SetBoxSize(100.0f, 150.0f);

		break;
	}

	case ECupHeadState::DuckShoot:
	{
		mAnimation->ChangeAnimation("Ground_DuckShoot");
		// 앉아서 쏘는 애니메이션 콜라이더 크기 설정
		// mBody->SetBoxSize(100.0f, 100.0f);
		mSprite->SetWorldScale(165.f, 220.f);  // 150 * 1.1, 200 * 1.1

		break;
	}

	case ECupHeadState::ShootUp:
	{
		mAnimation->ChangeAnimation("Shoot_Up");
		//mBody->SetBoxSize(100.0f, 150.0f);
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}

	case ECupHeadState::RunShoot:
	{
		mAnimation->ChangeAnimation("Run_Shooting_Straigh");
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}
	// 홀딩 키를 누르고, 위를 바라볼때,
	case ECupHeadState::Holding_Up:
	{
		mAnimation->ChangeAnimation("HOLD_UP");
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}
	// 홀딩 키를 누르고, 대각선 (위)
	case ECupHeadState::Holding_DiagonalUp:
	{
		mAnimation->ChangeAnimation("HOLD_DIAGONAL_UP");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	// 홀딩 키를 누르고, 대각선 (아래)
	case ECupHeadState::Holding_DiagonalDown:
	{
		mAnimation->ChangeAnimation("HOLD_DIAGONAL_DOWN");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Holding_Down:
	{
		mAnimation->ChangeAnimation("HOLD_DOWN");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Holding_Shoot:
	{
		mAnimation->ChangeAnimation("HOLD_SHOOTING");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Holding_DiagonalUp_Shoot:
	{
		mAnimation->ChangeAnimation("HOLD_SHOOTING_DIAGONAL_UP");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Holding_Up_Shoot:
	{
		mAnimation->ChangeAnimation("HOLD_SHOOTING_UP");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Holding_DiagonalDown_Shoot:
	{
		mAnimation->ChangeAnimation("HOLD_SHOOTING_DIAGONAL_DOWN");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Holding_Down_Shoot:
	{
		mAnimation->ChangeAnimation("HOLD_SHOOTING_DOWN");
		mSprite->SetWorldScale(150.f, 200.f);
		break;
	}
	case ECupHeadState::Bottom_Dash:
	{
		mAnimation->ChangeAnimation("DASH_AIR");
		//mBody->SetBoxSize(100.0f, 150.0f);
		// 150 * 1.1, 200 * 1.1
		mSprite->SetWorldScale(165.f, 220.f);  
		break;
	}
	case ECupHeadState::Air_Dash:
	{
		mAnimation->ChangeAnimation("DASH_AIR");
		//mBody->SetBoxSize(100.0f, 150.0f);
		// 150 * 1.1, 200 * 1.1
		mSprite->SetWorldScale(165.f, 220.f);  
		break;
	}
	case ECupHeadState::Parry_Pink:
	{
		mAnimation->ChangeAnimation("PARRY_PINK");
		mSprite->SetWorldScale(165.f, 220.f);

		CCupHead::CreateParryEffect();
		CCupHead::AddPlayerEXStack();

		CPauseSystem::Get_Instance()->PauseForDuration(0.3f);
		break;
	}
	case ECupHeadState::Potal:
	{
		mAnimation->ChangeAnimation("PLAYER_PORTAL");
		mSprite->SetWorldScale(165.f, 220.f);

		//CSceneManager::Get_Instance()->ChangeSceneWithFade<COverWorldLevel>();
		CCupHead::SetDoorToOverWorld(true);

		break;
	}
	case ECupHeadState::Intro_Animation:
	{
		mAnimation->ChangeAnimation("GROUND_INTRO_REGULAR");
		mSprite->SetWorldScale(135.f, 175.f);
		/*mSprite->SetPivot(0.5f, 0.3f);*/
		break;
	}
	case ECupHeadState::Hit:
	{
		mAnimation->ChangeAnimation("PLAYER_HIT");
		mSprite->SetWorldScale(150.f, 200.f);

		break;
	}
	case ECupHeadState::Ghost:
	{
		mAnimation->ChangeAnimation("Ground_Ghost");
		mSprite->SetWorldScale(150.0f, 200.0f);

		break;
	}
	// EX 스킬 애니메이션 연결
	case ECupHeadState::EX_Straight:
	{
		mAnimation->ChangeAnimation("Ex_Straight");
		mSprite->SetWorldScale(300.f, 300.f); // 크기는 적절히 조절

		break;
	}
	case ECupHeadState::EX_Up: // 기존 코드에 있던 EX_UP
	{
		mAnimation->ChangeAnimation("EX_UP");
		mSprite->SetWorldScale(300.f, 300.f);

		break;
	}
	case ECupHeadState::EX_Down:
	{
		mAnimation->ChangeAnimation("Ex_Down");
		mSprite->SetWorldScale(300.f, 300.f);

		break;
	}
	case ECupHeadState::EX_DiagonalUp:
	{
		mAnimation->ChangeAnimation("Ex_DiagonalUp");
		mSprite->SetWorldScale(300.f, 300.f);

		break;
	}
	case ECupHeadState::EX_DiagonalDown:
	{
		mAnimation->ChangeAnimation("Ex_DiagonalDown");
		mSprite->SetWorldScale(300.f, 300.f);

		break;
	}
	}

}