#include "pch.h"
#include "CElfMonsterObject.h"
#include <Engine/CSharedPtr.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CScene.h>

#include "CGravityBullet.h"
#include "CKnockbackBullet.h"

USINGNAMESPACE(Client)

CElfMonsterObject::CElfMonsterObject()
	: CMonsterObject()
{
}

CElfMonsterObject::CElfMonsterObject(const CElfMonsterObject& Prototype)
	: CMonsterObject(Prototype)
{
}

CElfMonsterObject::CElfMonsterObject(CElfMonsterObject&& Prototype) noexcept
	: CMonsterObject(Prototype)
{
}

CElfMonsterObject::~CElfMonsterObject()
{
}

BOOL CElfMonsterObject::Init()
{
	__super::Init();

	return TRUE;
}

HRESULT CElfMonsterObject::Update(float DeltaTime)
{
	__super::Update(DeltaTime);

#pragma region 일반 몬스터 -> 플레이어(회전)

	if (mTarget != nullptr)
	{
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

			float Angle = GetWorldPosition().GetViewTargetAngle(mTarget->GetWorldPosition());

			// 출력창 로그찍기 
			//std::wostringstream oss;
			//oss << L"Angle :" << Angle << L"\n";
			//OutputDebugStringW(oss.str().c_str());

			SetWorldRotationZ(Angle);
		}
	}

#pragma endregion  일반 몬스터 -> 플레이어(회전)

#pragma region 일반 몬스터 -> 그라비티 총알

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
#pragma endregion 일반 몬스터 -> 그라비티 총알

#pragma region 일반 몬스터 -> 산탄 총알
	mFireTime -= DeltaTime;
	if (mFireTime <= 0)
	{
		mFireTime = 1.0f;
		++mFireCount;

		Engine::FVector3D Rotation = this->GetWorldRotation();
		
		if (4 == mFireCount)
		{
			mFireCount = 0;

			// 총알 생성
			CBulletObject* BulletCenter = m_Scene->CreateObj<CBulletObject>("Bullet");
			BulletCenter->SetWorldScale(50.f, 50.f); // 크
			BulletCenter->SetWorldRotation(Rotation); // 자
			BulletCenter->SetWorldPos((this->GetWorldPosition())); //이
			BulletCenter->SetLifeTime(2.f);

			// 왼쪽 생성
			CBulletObject* BulletLeft = m_Scene->CreateObj<CBulletObject>("Bullet");
			BulletLeft->SetWorldScale(50.f, 50.f);
			BulletLeft->SetWorldRotation(Rotation.x, Rotation.y, Rotation.z - 45.f);
			BulletLeft->SetWorldPos((this->GetWorldPosition()));
			BulletLeft->SetLifeTime(2.f);

			// 오른쪽 생성
			CBulletObject* BulletRight = m_Scene->CreateObj<CBulletObject>("Bullet");
			BulletRight->SetWorldScale(50.f, 50.f);
			BulletRight->SetWorldRotation(Rotation.x, Rotation.y, Rotation.z + 45.f);
			BulletRight->SetWorldPos((this->GetWorldPosition()));
			BulletRight->SetLifeTime(2.f);
		}
		else
		{
			// 총알 생성
			CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
			Bullet->SetWorldScale(50.f, 50.f); // 크
			Bullet->SetWorldRotation(Rotation); // 자
			Bullet->SetWorldPos((this->GetWorldPosition())); //이
			Bullet->SetLifeTime(2.f);
		}
	}

#pragma endregion 일반 몬스터 -> 산탄 총알

#pragma region 일반 몬스터-> 넉백 총알
	if (mElif_KnockBackTarget != nullptr)
	{
		if (!mElif_KnockBackTarget->IsActive())
		{
			mElif_KnockBackTarget = nullptr;
		}
		else if (mElif_KnockBackTarget->IsEnable())
		{
			if (CKnockbackBullet* Knock = dynamic_cast<CKnockbackBullet*>(mElif_KnockBackTarget.Get()))
			{
				const FVector3D myPos = GetWorldPosition();
				const FVector3D bulletPos = Knock->GetWorldPosition();

				Knock->GetTarget();
				if (Knock->GetIsPush())
				{
					const FVector3D myPos = GetWorldPosition();
					const FVector3D bulletPos = Knock->GetWorldPosition();

					FVector3D dir = myPos - bulletPos; // away from bullet
					if (dir.Length() > 1.f)
					{
						dir.Normalize();
						const float pushSpeed = 50.0f;
						SetWorldPos(myPos + dir * pushSpeed * DeltaTime);
					}
				}
			}
		}
	}
#pragma endregion 일반 몬스터-> 넉백 총알

	return S_OK;
}
