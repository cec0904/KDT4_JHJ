#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CSharedPtr.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CScene.h>

/// <summery>
/// For this
/// </summery>
#include "CGoblinMonsterObject.h"

/// <summery>
/// For Client
/// </summery>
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

		}
		else
		{
			mbIsAttack = FALSE;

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
			if (Client::CGravityBullet* Gravity = dynamic_cast<CGravityBullet*>(mGrivityTarget.Get()))
			{
				if (Gravity->GetIsPull())
				{

					// 총알
					FVector3D MyPos = GetWorldPosition();

					// 엘프, 고블린 몬스터의 위치 싹싹
					FVector3D TargetPos = mGrivityTarget->GetWorldPosition();

					// 강사님이 기억하라고 했던 공식
					FVector3D Dir = TargetPos - MyPos;
					Dir.Normalize();

					// 이동 속도
					float Speed = 100.0f; 

					// 싹싹
					FVector3D NewPos = MyPos + Dir * Speed * DeltaTime;
					this->SetWorldPos(NewPos);
				}
			}
		}
	}
#pragma endregion 일반 몬스터 -> 그라비티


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


	return S_OK;
}

HRESULT CGoblinMonsterObject::PostRender(FLOAT DeltaTime)
{
	CMonsterObject::PostRender(DeltaTime);

	return S_OK;
}
