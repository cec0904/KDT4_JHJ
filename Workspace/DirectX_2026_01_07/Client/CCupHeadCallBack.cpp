#include "pch.h"
#include <Engine/CTimer.h>
#include <Engine/CScene.h>
#include <Engine/CGameEngineRandom.h>
#include <Engine/CInput.h>

#include "CCupHead.h"

#include "CPeashotSparkEffect.h"
#include "CSpreadSparkEffect.h"
#include "CPeashooter.h"
#include "CSpread.h"

#include "CPeashooter_EX.h"
#include "CSpread_EX.h"

#include "CMoveDust.h"
#include "CJumpDust.h"
#include "CDashDust.h"
#include "CParryEffect.h"

#include "CCharge_Up_EX.h"
#include "CDust_Ex.h"
#include "CCloudPlatform.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

#pragma region 기본 총알 발사
void CCupHead::FirePeashooterBasic(float DeltaTime)
{
	if (true == this->m_FirePeashooter.IsReadyTime())
	{
		// 발사 순서 카운터 업데이트 (0~5 반복)
		m_projectileSet++;
		if (m_projectileSet > 5)
		{
			m_projectileSet = 0;
		}

		const bool isRight = !this->GetDirect();
		const bool isLeft = this->GetDirect();
		const bool isUp = this->GetUp();
		const bool isDuck = this->GetDuck();
		const bool isDiagUp = mTryingToMoveDiagonallyUp;
		const bool isDiagDown = mTryingToMoveDiagonallyDown;
		const bool isHeld = m_bIsHeld;

		// 우선순위: 복잡한 조건 → 단순한 조건
		// 대각선 발사 (가장 구체적)
		if (isUp && !isDuck && isRight && isDiagUp)
		{
			// 9. 오른쪽 대각선 위
			CreatePeashooter(80.f, 80.f, 45.0f);
			CreateSparkEffect(65.f, 45.f);  
		}
		else if (isUp && !isDuck && isLeft && isDiagUp)
		{
			// 10. 왼쪽 대각선 위
			CreatePeashooter(-80.f, 80.f, 135.0f);
			CreateSparkEffect(-65.f, 45.f);
		}
		else if (!isUp && isDuck && isRight && isDiagDown && isHeld)
		{
			// 4. 오른쪽 대각선 아래
			CreatePeashooter(80.f, -65.f, 320.0f);
			CreateSparkEffect(80.f, -60.f); 
		}
		else if (!isUp && isDuck && isLeft && isDiagDown && isHeld)
		{
			// 6. 왼쪽 대각선 아래
			CreatePeashooter(-80.f, -65.f, 220.0f);
			CreateSparkEffect(-80.f, -60.f); 
		}
		// 위/아래 발사
		else if (isUp && !isDuck && isRight && !isDiagUp)
		{
			// 7. 위쪽 발사 (오른쪽)
			CreatePeashooter(20.f, 80.f, 90.0f);
			CreateSparkEffect(20.f, 85.f);  
		}
		else if (isUp && !isDuck && isLeft && !isDiagUp)
		{
			// 8. 위쪽 발사 (왼쪽)
			CreatePeashooter(-20.f, 80.f, 90.0f);
			CreateSparkEffect(-20.f, 85.f); 
		}
		else if (!isUp && isDuck && isRight && !isDiagDown && isHeld)
		{
			// 12. 오른쪽 아래 (홀드)
			CreatePeashooter(30.f, -65.f, 270.0f);
			CreateSparkEffect(30.f, -60.f); 
		}
		else if (!isUp && isDuck && isLeft && !isDiagDown && isHeld)
		{
			// 11. 왼쪽 아래 (홀드)
			CreatePeashooter(-30.f, -65.f, 270.0f);
			CreateSparkEffect(-30.f, -60.f);  
		}
		// 앉아서 발사
		else if (isRight && !isUp && isDuck && !isHeld)
		{
			// 3. 오른쪽 앉아서
			CreatePeashooter(80.f, -25.f, 0.0f);
			CreateSparkEffect(80.f, -20.f);  
		}
		else if (isLeft && !isUp && isDuck && !isHeld)
		{
			// 5. 왼쪽 앉아서
			CreatePeashooter(-80.f, -25.f, 180.0f);
			CreateSparkEffect(-80.f, -20.f); 
		}
		// 기본 발사 (가장 단순)
		else if (isRight && !isUp && !isDuck)
		{
			// 1. 오른쪽 정면
			CreatePeashooter(80.f, -10.f, 0.0f);
			CreateSparkEffect(80.f, -5.f);
		}
		else if (isLeft && !isUp && !isDuck)
		{
			// 2. 왼쪽 정면
			CreatePeashooter(-80.f, -10.f, 180.0f);
			CreateSparkEffect(-80.f, -5.f);
		}
	}
}

void CCupHead::FireSpreadBasic(float DeltaTime)
{
	if (true == this->m_FireSpread.IsReadyTime())
	{
		// 발사 순서 카운터 업데이트 (0~5 반복)
		const bool isRight = !this->GetDirect();
		const bool isLeft = this->GetDirect();
		const bool isUp = this->GetUp();
		const bool isDuck = this->GetDuck();
		const bool isDiagUp = mTryingToMoveDiagonallyUp;
		const bool isDiagDown = mTryingToMoveDiagonallyDown;
		const bool isHeld = m_bIsHeld;

		// 우선순위: 복잡한 조건 → 단순한 조건
		// 대각선 발사 (가장 구체적)
		if (isUp && !isDuck && isRight && isDiagUp)
		{
			// 9. 오른쪽 대각선 위
			CreateSpreadMulti(80.f, 80.f, 40.0f, 4, 5.f);

			CreateSpreadEffect(65.f, 45.f);
		}
		else if (isUp && !isDuck && isLeft && isDiagUp)
		{
			// 10. 왼쪽 대각선 위
			CreateSpreadMulti(-80.f, 80.f, 130.0f, 4, 5.f);

			CreateSpreadEffect(-65.f, 45.f);
		}
		else if (!isUp && isDuck && isRight && isDiagDown && isHeld)
		{
			// 4. 오른쪽 대각선 아래 (클리어)
			CreateSpreadMulti(80.f, -65.f, 320.0f, 4, 5.f);

			CreateSpreadEffect(80.f, -60.f);
		}
		else if (!isUp && isDuck && isLeft && isDiagDown && isHeld)
		{
			// 6. 왼쪽 대각선 아래 (클리어)
			CreateSpreadMulti(-80.f, -65.f, 200.0f, 4, 5.f);

			CreateSpreadEffect(-80.f, -60.f);
		}
		// 위/아래 발사
		else if (isUp && !isDuck && isRight && !isDiagUp)
		{
			// 7. 위쪽 발사 (오른쪽) (클리어)
			CreateSpreadMulti(20.f, 80.f, 90.0f, 4, 5.f);

			CreateSpreadEffect(20.f, 85.f);
		}
		else if (isUp && !isDuck && isLeft && !isDiagUp)
		{
			// 8. 위쪽 발사 (왼쪽) (클리어)
			CreateSpreadMulti(-20.f, 80.f, 90.0f, 4, 5.f);

			CreateSpreadEffect(-20.f, 85.f);
		}
		else if (!isUp && isDuck && isRight && !isDiagDown && isHeld)
		{
			// 12. 오른쪽 아래 (홀드) (클리어)
			CreateSpreadMulti(30.f, -65.f, 270.0f, 4, 5.f);

			CreateSpreadEffect(30.f, -60.f);
		}
		else if (!isUp && isDuck && isLeft && !isDiagDown && isHeld)
		{
			// 11. 왼쪽 아래 (홀드) (클리어)
			CreateSpreadMulti(-30.f, -65.f, 270.0f, 4, 5.f);

			CreateSpreadEffect(-30.f, -60.f);
		}
		// 앉아서 발사
		else if (isRight && !isUp && isDuck && !isHeld)
		{
			// 3. 오른쪽 앉아서 (클리어)
			CreateSpreadMulti(80.f, -25.f, 0.0f, 4, 5.f);

			CreateSpreadEffect(80.f, -20.f);
		}
		else if (isLeft && !isUp && isDuck && !isHeld)
		{
			// 5. 왼쪽 앉아서 (클리어)
			CreateSpreadMulti(-80.f, -25.f, 180.0f, 4, 5.f);

			CreateSpreadEffect(-80.f, -20.f);
		}
		// 기본 발사 (가장 단순)
		else if (isRight && !isUp && !isDuck)
		{
			// 1. 오른쪽 정면 (클리어)
			CreateSpreadMulti(80.f, -10.f, 0.0f, 4, 5.f);

			CreateSpreadEffect(80.f, -5.f);
		}
		else if (isLeft && !isUp && !isDuck)
		{
			// 2. 왼쪽 정면 (클리어)
			CreateSpreadMulti(-80.f, -10.f, 180.0f, 4, 5.f);

			CreateSpreadEffect(-80.f, -5.f);
		}
	}
}

void CCupHead::CreatePeashooter(float offsetX, float offsetY, float angle)
{
	FVector3D wobbleOffset = {};
	const float wobbleAmount = 10.f; // 흔들리는 정도

	switch (m_projectileSet)
	{
	case 1:
	case 4:
		// 정면 발사 기준, 약간 위에서 발사되도록 y 오프셋 추가한다. 즉, +10
		wobbleOffset.y = wobbleAmount;
		break;
	case 2:
	case 3:
		// 정면 발사 기준, 약간 아래에서 발사되도록 y 오프셋 추가한다. 즉. -10 
		wobbleOffset.y = -wobbleAmount;
		break;
	default:
		// case 1, 2, default는 y출 와리가리 없음
		break;
	}

	// 흔들림 효과가 있는 case문만 있는 경우만 회전행렬 계산
	if (m_projectileSet != 0 && m_projectileSet != 5)
	{
		// 1. Z축을 기준으로 발사 각도만큼 회전하는 행렬을 생성.
		FMatrix matRot;
		matRot.RotationZ(angle);

		// 2. 생성된 회전 행렬을 사용해 wobbleOffset 벡터를 회전

		// 여기서 중요!! 외우자 형준아
		// TransformNormal은 회전, 크기만 변경하고, 이동은 무시
		// TransformCoordd은 회전, 크기, 이동까지 포함해서 변경!
		wobbleOffset = wobbleOffset.TransformNormal(matRot);
	}

	// 3. CPeashooter 불렛을 만들어주고, 계산된 오프셋을 더해준다.
	CPeashooter* bullet = m_Scene->CreateObj<CPeashooter>("Peashooter");
	bullet->GetRootComponent()->SetWorldPos(
		mRootComponent->GetWorldPosition().x + offsetX + wobbleOffset.x,
		mRootComponent->GetWorldPosition().y + offsetY + wobbleOffset.y
	);
	bullet->SetBulletDirection(angle);	
}

void CCupHead::CreatePeashooter_EX(float offsetX, float offsetY, float angle)
{
	// 3. CPeashooter 불렛을 만들어주고, 계산된 오프셋을 더해준다.
	CPeashooter_EX* EX_bullet = m_Scene->CreateObj<CPeashooter_EX>("CPeashooter_EX");
	EX_bullet->SetZOrder(Engine::Z_Order::CPeashooter_EX);
	EX_bullet->GetRootComponent()->SetWorldPos(
		mRootComponent->GetWorldPosition().x + offsetX,
		mRootComponent->GetWorldPosition().y + offsetY
	);
	EX_bullet->SetBulletDirection(angle);
}

void CCupHead::CreateSpread(float offsetX, float offsetY, float angle)
{
	// 3. CPeashooter 불렛을 만들어주고, 계산된 오프셋을 더해준다.
	CSpread* bullet = m_Scene->CreateObj<CSpread>("Spread");
	bullet->GetRootComponent()->SetWorldPos(
		mRootComponent->GetWorldPosition().x + offsetX,
		mRootComponent->GetWorldPosition().y + offsetY
	);
	bullet->SetBulletDirection(angle);
}

void CCupHead::CreateSpread_EX(float offsetX, float offsetY, float angle)
{
	// 3. CPeashooter 불렛을 만들어주고, 계산된 오프셋을 더해준다.
	CSpread_EX* bullet = m_Scene->CreateObj<CSpread_EX>("Spread_EX");
	bullet->GetRootComponent()->SetWorldPos(
		mRootComponent->GetWorldPosition().x + offsetX,
		mRootComponent->GetWorldPosition().y + offsetY
	);
	bullet->SetBulletDirection(angle);
}

void CCupHead::CreateSpreadMulti(float offsetX, float offsetY, float centerAngle, int count, float angleStep)
{
	// 1. 전체 부채꼴의 각도 범위 계산 (예: 3발, 간격 20도 -> 전체 40도 범위)
	CONST float totalSpreadAngle = angleStep * (count - 1);

	// 2. 시작 각도 계산 (중심에서 절반만큼 뺀 곳부터 시작)
	// 예: 중심 90도, 전체 40도 -> 시작은 70도
	CONST float startAngle = centerAngle - (totalSpreadAngle / 2.0f);

	// 3. 반복문으로 생성
	for (size_t i = 0; i < count; ++i)
	{
		// 현재 총알의 각도 계산
		CONST float currentAngle = startAngle + (angleStep * i);

		// 기존 단일 생성 함수 호출
		CreateSpread(offsetX, offsetY, currentAngle);
	}
}

void CCupHead::CreateSparkEffect(float offsetX, float offsetY)
{
	CPeashotSparkEffect* effect = m_Scene->CreateObj<CPeashotSparkEffect>("SparkEffect");

	// 애니메이션 설정
	effect->SetAnimation("WEAPON_PEASHOT_SPARK", 0.2f, 1.0f, false, false);

	// 위치 설정
	FVector3D worldPos = mSprite->GetWorldPosition();
	effect->SetWorldPos(worldPos.x + offsetX, worldPos.y + offsetY);
	effect->SetWorldScale(45.0f, 45.0f);

	// 캐릭터 추적 설정
	effect->SetFollowTarget(mSprite, offsetX, offsetY);
}

void CCupHead::CreateSpreadEffect(float offsetX, float offsetY)
{
	CSpreadSparkEffect* effect = m_Scene->CreateObj<CSpreadSparkEffect>("SpreadSparkEffect");

	// 애니메이션 설정
	effect->SetAnimation("CCupHead_Spread_Spawn", 0.2f, 1.0f, false, false);

	// 위치 설정
	FVector3D worldPos = mSprite->GetWorldPosition();
	effect->SetWorldPos(worldPos.x + offsetX, worldPos.y + offsetY);
	effect->SetWorldScale(255.0f, 255.0f);

	// 캐릭터 추적 설정
	effect->SetFollowTarget(mSprite, offsetX, offsetY);
}

void CCupHead::CreateMoveDust()
{
	// 먼지 이펙트 생성
	CMoveDust* dust = m_Scene->CreateObj<CMoveDust>("MoveDust");
	dust->SetZOrder(Engine::Z_Order::BackEffect);

	// 랜덤 타입 결정
	int randType = CGameEngineRandom::MainRandom.RandomInt(0, 2);
	dust->SetDustType(static_cast<Move::Dust::Type>(randType));

	// 위치 설정 (플레이어 발밑)
	FVector3D playerPos = mRoot->GetWorldPosition();
	playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	dust->SetStartPostion(playerPos);

	// 방향 설정
	dust->SetFlip(GetDirect());
}
void CCupHead::CreateJumpDust()
{
	// 먼지 이펙트 생성
	CJumpDust* Jumpdust = m_Scene->CreateObj<CJumpDust>("JumpDust");

	//if (m_CurrentPlatform != nullptr)
	//{
	//	Client::CCloudPlatform* cloud = dynamic_cast<Client::CCloudPlatform*>(m_CurrentPlatform);
	//	if (cloud && cloud->mIsMoving)
	//	{
	//		Jumpdust->SetZOrder(Engine::DragonZorder::BackEffect);
	//		/////2025-12-29 수정 /////
	//		// 위치 설정 (플레이어 발밑)
	//		FVector3D playerPos = mRoot->GetWorldPosition();
	//		playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정

	//		// [수정] 플레이어를 이동시키는 것이 아니라, 먼지의 생성 위치만 구름 속도만큼 보정합니다.
	//		Engine::FVector3D cloudMove = cloud->mVelocity * Engine::CTimer::Get_Instance()->Get_DeltaTime();
	//		playerPos += cloudMove;

	//		Jumpdust->SetStartPostion({ playerPos.x + -40.0f, playerPos.y, playerPos.z });
	//		Jumpdust->SetWorldScale(180.0f, 180.f);
	//	}
	//}
	//else
	//{
	//	Jumpdust->SetZOrder(Engine::Z_Order::BackEffect);

	//	// 위치 설정 (플레이어 발밑)
	//	FVector3D playerPos = mRoot->GetWorldPosition();
	//	playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	//	Jumpdust->SetStartPostion(playerPos);
	//	Jumpdust->SetWorldScale(180.0f, 180.f);
	//}

	if (m_Scene->GetSceneType() == Client::ELevelType::DragonLevel)
	{
		Jumpdust->SetZOrder(Engine::DragonZorder::BackEffect);

		// 위치 설정 (플레이어 발밑)
		FVector3D playerPos = mRoot->GetWorldPosition();
		playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
		Jumpdust->SetStartPostion(playerPos);
		Jumpdust->SetWorldScale(180.0f, 180.f);
	}
	else
	{
		Jumpdust->SetZOrder(Engine::Z_Order::BackEffect);

		// 위치 설정 (플레이어 발밑)
		FVector3D playerPos = mRoot->GetWorldPosition();
		playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
		Jumpdust->SetStartPostion(playerPos);
		Jumpdust->SetWorldScale(180.0f, 180.f);
	}

	// 방향 설정
	Jumpdust->SetFlip(GetDirect());
}

void CCupHead::CreateCloudJumpDust()
{
	// 먼지 이펙트 생성
	CJumpDust* Jumpdust = m_Scene->CreateObj<CJumpDust>("JumpDust");
	Jumpdust->SetZOrder(Engine::DragonZorder::BackEffect);

	// 위치 설정 (플레이어 발밑)
	//FVector3D playerPos = mRoot->GetWorldPosition();
	//playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	Engine::FVector3D CloundPos = m_CurrentPlatform->GetWorldPosition();
	Jumpdust->SetStartPostion(CloundPos);
	Jumpdust->SetWorldScale(180.0f, 180.f);

	// 방향 설정
	Jumpdust->SetFlip(GetDirect());
}

void CCupHead::CreateDashDust()
{
	// 먼지 이펙트 생성
	CDashDust* DashDust = m_Scene->CreateObj<CDashDust>("JumpDust");
	DashDust->SetZOrder(Engine::Z_Order::BackEffect);

	// 위치 설정 (플레이어 발밑)
	FVector3D playerPos = mRoot->GetWorldPosition();
	playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	DashDust->SetStartPostion(playerPos);
	DashDust->SetWorldScale(180.0f, 180.f);

	// 방향 설정
	DashDust->SetFlip(GetDirect());
}

void CCupHead::CreateParryEffect()
{
	// Parry 이펙트 생성
	CParryEffect* ParryEffect = m_Scene->CreateObj<CParryEffect>("ParryEffect");
	ParryEffect->SetZOrder(Engine::Z_Order::BackEffect);

	// 위치 설정
	FVector3D playerPos = mRoot->GetWorldPosition();
	//playerPos.y -= mBody->GetBoxSize().y / 2.f; // 발밑으로 위치 조정
	ParryEffect->SetStartPostion(playerPos);
	ParryEffect->SetWorldScale(180.0f, 180.f);

	// 방향 설정
	ParryEffect->SetFlip(GetDirect());

	CCupHead::ParrySound(true);
	CCupHead::ParrySuccessSound(true);
}


void CCupHead::CreateCharge_Up_Ex_Effect()
{
	// Charge_Up_Ex 이펙트
	CCharge_Up_EX* Charge_Up_Ex = m_Scene->CreateObj<Client::CCharge_Up_EX>("Charge_Up_EX");
	Charge_Up_Ex->SetName("Charge_Up_Ex");
	Charge_Up_Ex->SetZOrder(Engine::Z_Order::Effect);

	Engine::FVector3D playerPos = mRoot->GetWorldPosition();

	Charge_Up_Ex->SetStartPostion(playerPos);
	Charge_Up_Ex->SetWorldScale(256.0f, 256.0f, 0.0f);

	const bool isDirect = this->GetDirect();

	Charge_Up_Ex->SetFlip(isDirect);
}

void CCupHead::CreateDust_Ex_Effect(const Client::EDust_Ex_Type::Type& DustDirectType)
{
	switch (DustDirectType)
	{
	case Client::EDust_Ex_Type::EX_UP:
	{
		// Dust_Effect_Ex 이펙트
		CDust_Ex* CDust_Ex_Effect = m_Scene->CreateObj<Client::CDust_Ex>("CDust_Ex");
		CDust_Ex_Effect->SetName("CDust_Ex");
		CDust_Ex_Effect->SetZOrder(Engine::Z_Order::Effect);

		Engine::FVector3D playerPos = mRoot->GetWorldPosition();

		CDust_Ex_Effect->SetStartPostion(playerPos);
		CDust_Ex_Effect->SetWorldScale({ 512.0f, 512.0f, 0.0f });

		CDust_Ex_Effect->SetAnimationRotation(90.0f);

		//const bool isDirect = this->GetDirect();

		//CDust_Ex_Effect->SetFlip(isDirect);
		break;
	}
	case Client::EDust_Ex_Type::Ex_Straight:
	{
		// Dust_Effect_Ex 이펙트
		CDust_Ex* CDust_Ex_Effect = m_Scene->CreateObj<Client::CDust_Ex>("CDust_Ex");
		CDust_Ex_Effect->SetName("CDust_Ex");
		CDust_Ex_Effect->SetZOrder(Engine::Z_Order::Effect);

		Engine::FVector3D playerPos = mRoot->GetWorldPosition();

		CDust_Ex_Effect->SetStartPostion(playerPos);
		CDust_Ex_Effect->SetWorldScale({ 512.0f, 512.0f, 0.0f });

		CDust_Ex_Effect->SetAnimationRotation(0.0f);

		const bool isDirect = this->GetDirect();

		CDust_Ex_Effect->SetFlip(isDirect);

		break;
	}
	case Client::EDust_Ex_Type::Ex_DiagonalUp:
	{
		// Dust_Effect_Ex 이펙트
		CDust_Ex* CDust_Ex_Effect = m_Scene->CreateObj<Client::CDust_Ex>("CDust_Ex");
		CDust_Ex_Effect->SetName("CDust_Ex");
		CDust_Ex_Effect->SetZOrder(Engine::Z_Order::Effect);

		Engine::FVector3D playerPos = mRoot->GetWorldPosition();

		CDust_Ex_Effect->SetStartPostion(playerPos);
		CDust_Ex_Effect->SetWorldScale({ 512.0f, 512.0f, 0.0f });

		

		const bool isDirect = this->GetDirect();

		if (isDirect)
		{
			CDust_Ex_Effect->SetAnimationRotation(150.0f);
		}
		else
		{
			CDust_Ex_Effect->SetAnimationRotation(40.0f);
		}

		break;
	}
	case Client::EDust_Ex_Type::Ex_DiagonalDown:
	{
		// Dust_Effect_Ex 이펙트
		CDust_Ex* CDust_Ex_Effect = m_Scene->CreateObj<Client::CDust_Ex>("CDust_Ex");
		CDust_Ex_Effect->SetName("CDust_Ex");
		CDust_Ex_Effect->SetZOrder(Engine::Z_Order::Effect);

		Engine::FVector3D playerPos = mRoot->GetWorldPosition();

		CDust_Ex_Effect->SetStartPostion(playerPos);
		CDust_Ex_Effect->SetWorldScale({ 512.0f, 512.0f, 0.0f });



		const bool isDirect = this->GetDirect();

		if (isDirect)
		{
			CDust_Ex_Effect->SetAnimationRotation(220.0f);
		}
		else
		{
			CDust_Ex_Effect->SetAnimationRotation(320.0f);
		}

		break;
	}
	case Client::EDust_Ex_Type::Ex_Down:
	{
		// Dust_Effect_Ex 이펙트
		CDust_Ex* CDust_Ex_Effect = m_Scene->CreateObj<Client::CDust_Ex>("CDust_Ex");
		CDust_Ex_Effect->SetName("CDust_Ex");
		CDust_Ex_Effect->SetZOrder(Engine::Z_Order::Effect);

		Engine::FVector3D playerPos = mRoot->GetWorldPosition();

		CDust_Ex_Effect->SetStartPostion(playerPos);
		CDust_Ex_Effect->SetWorldScale({ 512.0f, 512.0f, 0.0f });

		const bool isDirect = this->GetDirect();

		
		if (isDirect)
		{
			CDust_Ex_Effect->SetAnimationRotation(270.0f);
		}
		else
		{
			CDust_Ex_Effect->SetAnimationRotation(270.0f);

			const float PlayerPosCorrectionY = playerPos.x + 20.0f;

			CDust_Ex_Effect->SetStartPostion({ PlayerPosCorrectionY, playerPos.y, playerPos .z});
		}

		break;
	}
	default:
		break;
	}

	

}



#pragma endregion 기본 총알 발사

void CCupHead::Peashooter_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		ASSET_MGR->GetSoundManager()->Play("player_default_fire_loop_01");
	}
	else
	{
		ASSET_MGR->GetSoundManager()->Stop("player_default_fire_loop_01");
	}
}

void CCupHead::Spread_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->Play("player_Spread_fire_loop_01");
	}
	else
	{
		ASSET_MGR->GetSoundManager()->Stop("player_Spread_fire_loop_01");
	}
}

void CCupHead::Jump_SoundOn(const bool& _SoundOn)
{
	int iRnadomCount = CGameEngineRandom::MainRandom.RandomInt(0, 2);

	if (_SoundOn)
	{
		if (0 == iRnadomCount)
		{
			//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_jump_01");
		}
		else if (1 == iRnadomCount)
		{
			//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_jump_01");
		}
		else if (2 == iRnadomCount)
		{
			//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_jump_01");
		}
	}
	else
	{
		return;
	}
}

void CCupHead::Land_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		ASSET_MGR->GetSoundManager()->PlayOneShot("player_land_ground_01");
	}
}

void CCupHead::Dash_SoundOn(const bool& _SoundOn)
{
	int iRnadomCount = CGameEngineRandom::MainRandom.RandomInt(0, 2);

	if (_SoundOn)
	{
		if (0 == iRnadomCount)
		{
			//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_dash_01");
		}
		else if (1 == iRnadomCount)
		{
			//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_dash_02");
		}
		else if (2 == iRnadomCount)
		{
			//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_dash_03");
		}
	}
	else
	{
		return;
	}
}

void CCupHead::EX_ImpactSoundOn(const bool& _SoundOn)
{
	int iRnadomCount = CGameEngineRandom::MainRandom.RandomInt(0, 2);

	if (0 == iRnadomCount)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		ASSET_MGR->GetSoundManager()->PlayOneShot("player_weapon_charge_full_impact_01");
	}
	else if (1 == iRnadomCount)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		ASSET_MGR->GetSoundManager()->PlayOneShot("player_weapon_charge_full_impact_02");
	}
	else if (2 == iRnadomCount)
	{
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("SFX", 4);
		ASSET_MGR->GetSoundManager()->PlayOneShot("player_weapon_charge_full_impact_03");
	}
}

void CCupHead::ParrySound(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->PlayOneShot("sfx_player_parry_slap_01");
	}
	else
	{
		return;
	}
}

void CCupHead::ParrySuccessSound(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		// 플레이어 스택이 4 이하?
		if (iPlayerEXStack <= 4)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_parry_power_up_hit_01");
		}
		// 플레이어 스택이 5 이상
		else if (iPlayerEXStack >= 5)
		{
			ASSET_MGR->GetSoundManager()->PlayOneShot("player_parry_power_up_full");
		}
	}
	else
	{
		return;
	}
}