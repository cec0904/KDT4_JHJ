#include "pch.h"
#include "CGoblinMonsterObject.h"
#include <Engine/CSharedPtr.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CScene.h>


#include "CGravityBullet.h"
#include "CKnockbackBullet.h"

USINGNAMESPACE(Client)

CGoblinMonsterObject::CGoblinMonsterObject()
	:CMonsterObject()
{

}

CGoblinMonsterObject::CGoblinMonsterObject(const CGoblinMonsterObject& Prototype)
	:CMonsterObject(Prototype)
{
}

CGoblinMonsterObject::CGoblinMonsterObject(CGoblinMonsterObject&& Prototype) noexcept
	:CMonsterObject(Prototype)
{

}

CGoblinMonsterObject::~CGoblinMonsterObject()
{

}

BOOL CGoblinMonsterObject::Init()
{
	__super::Init();

	return TRUE;
}

HRESULT CGoblinMonsterObject::Update(float DeltaTime)
{
	__super::Update(DeltaTime);

#pragma region 일반 몬스터 -> 플레이어
	if (!mTarget->IsActive())
	{
		mTarget = nullptr;
	}
	else if (mTarget->IsEnable())
	{
		//타겟을 바라보는 벡터
		//내가 타겟을 바라보는 방향 벡터는 ?
		// 타겟 위치 - 자기자신 위치 == 방향벡터 
		//FVector3D ViewDir = mTarget->GetWorldPosition() - GetWorldPosition();
		//// 단위벡터로 만들어준다. (단위벡터 : 길이가 1인 벡터 )
		//ViewDir.Normalize();

		//float Angle = FVector3D::Axis[EAxis::Y].GetAngle(ViewDir);

		//FLOAT Distance = this->GetWorldPosition().Length() - mTarget->GetWorldPosition().Length();
		// 유클리드 벡터 정리하자!
		// 1-1. Nomalize(); 를 하면 방향만
		// 1-2. Length()를 하면, 크기 즉 거리를 구할 수 있다. 
		Engine::FVector3D ViewDir = (this->GetWorldPosition() - mTarget->GetWorldPosition());
		FLOAT fDistance = ViewDir.Length();


		FLOAT AttackLength = 150.0f;

		if (AttackLength >= fDistance)
		{
			mAngle = GetWorldPosition().GetViewTargetAngle(mTarget->GetWorldPosition());

			// 출력창 로그찍기 
			//std::wostringstream oss;
			//oss << L"Angle :" << Angle << L"\n";
			//OutputDebugStringW(oss.str().c_str());

			SetWorldRotationZ(mAngle);

			mbIsAttack = TRUE;

			//std::cout << "플레이어 인식 O" << std::endl;
#if defined(_DEBUG)
			COUT("플레이어 인식 O")
#endif
		}
		else
		{
			mbIsAttack = FALSE;

			//std::cout << "플레이어 인식 X" << std::endl;
#if defined(_DEBUG)
			COUT("플레이어 인식 X")
#endif
		}
	}
#pragma endregion  일반 몬스터 -> 플레이어

#pragma region  일반 몬스터 -> 그라비티 총알

	if (mGrivityTarget != nullptr)
	{
		if (!mGrivityTarget->IsActive())
		{
			mGrivityTarget = nullptr;
		}
		else if (mGrivityTarget->IsEnable())
		{
			if (auto* Gravity = dynamic_cast<CGravityBullet*>(mGrivityTarget.Get()))
			{
				if (Gravity->GetIsPull())
				{

					FVector3D MyPos = GetWorldPosition();
					FVector3D TargetPos = mGrivityTarget->GetWorldPosition();

					// 방향 벡터 계산
					FVector3D Dir = TargetPos - MyPos;
					Dir.Normalize();

					// 이동 속도
					float Speed = 100.0f; // 초당 100 유닛

					// 프레임 시간 기준 이동
					FVector3D NewPos = MyPos + Dir * Speed * DeltaTime;
					this->SetWorldPos(NewPos);
				}
			}
		}
	}
#pragma endregion 일반 몬스터 -> 넉백 총알

#pragma region 일반 몬스터-> 넉백 총알
	if (mGoblin_KnockBackTarget != nullptr)
	{
		if (!mGoblin_KnockBackTarget->IsActive())
		{
			mGoblin_KnockBackTarget = nullptr;
		}
		else if (mGoblin_KnockBackTarget->IsEnable())
		{
			if (auto* Knock = dynamic_cast<CKnockbackBullet*>(mGoblin_KnockBackTarget.Get()))
			{
				const FVector3D myPos = GetWorldPosition();
				const FVector3D bulletPos = Knock->GetWorldPosition();


				if (Knock->GetIsPush())
				{
					FVector3D dir = myPos - bulletPos;
					if (dir.Length() > 1.f)
					{
						dir.Normalize();
						CONST FLOAT pushSpeed = 50.0f; // 필요 시 조정
						SetWorldPos(myPos + dir * pushSpeed * DeltaTime);
					}
				}
			}
		}
	}
#pragma endregion 일반 몬스터-> 넉백 총알

	return S_OK;
}

HRESULT CGoblinMonsterObject::PreRender(FLOAT DeltaTime)
{
	CMonsterObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CGoblinMonsterObject::Render(FLOAT DeltaTime)
{
	CMonsterObject::Render(DeltaTime);


	ImGui::Begin("Monster Info");

	if (mbIsAttack)
	{
		ImGui::Text("AngleTrue = TRUE");
	}
	else
	{
		ImGui::Text("AngleTrue = FALSE");
	}

	
	ImGui::Text("Angle = %.2f", mAngle);

	ImGui::End();



	return S_OK;
}

HRESULT CGoblinMonsterObject::PostRender(FLOAT DeltaTime)
{
	CMonsterObject::PostRender(DeltaTime);

	return S_OK;
}
