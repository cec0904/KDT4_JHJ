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
#include "CGunnerMonster.h"

/// <summery>
/// For Client
/// </summery>
#include "CPlayerObject.h"
#include "CGravityBullet.h"
#include "CKnockbackBullet.h"

USINGNAMESPACE(Client)

CGunnerMonster::CGunnerMonster()
	: CMonsterObject()
{
}

CGunnerMonster::CGunnerMonster(const CGunnerMonster& Prototype)
	: CMonsterObject(Prototype)
{
}

CGunnerMonster::CGunnerMonster(CGunnerMonster&& Prototype) noexcept
	: CMonsterObject(Prototype)

{
}

CGunnerMonster::~CGunnerMonster()
{
}

BOOL CGunnerMonster::Init()
{
	if (!CMonsterObject::Init())
	{
		return false;
	}

	mRoot->SetTexture("Porori", TEXT("Texture/Porori.png"), 0);
	//mRoot->AddTexture(0, "BonoBono", TEXT("Texture/Level/TitleLevel/Title_Background.png"), 0);
	mRoot->SetTint(1.f, 1.f, 1.f);
	mRoot->SetPivot(0.5f, 0.5f);
	mRoot->SetOpacity(1.0f);

	SetTarget(m_Scene->FindObjectFromType<CPlayerObject>());

	return true;
}


HRESULT CGunnerMonster::Update(FLOAT DeltaTime)
{
	CMonsterObject::Update(DeltaTime);

	
	if (mHP <= 0)
	{
		Destroy();
	}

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

	//발사하기 샘플 
	mFireTime -= DeltaTime;
	if (mFireTime <= 0)
	{
		mFireTime = 1.f;
		//총알 발사 카운트 체크 
		++mFireCount;

		CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
		Bullet->SetBulletCollisionProfile("MonsterAttack");
		Bullet->SetWorldScale(50.f, 50.f);
		Bullet->SetWorldRotation(GetWorldRotation());
		Bullet->SetWorldPos(GetWorldPosition());

		Bullet->SetLifeTime(2.f);

		// 숙제
		// 몬스터가 발사하다가 4번째 탄은 산탄으로 발사하기  45각도 3발 산탄 
		// 지금 총알이 4번재 총알이니?
		if (mFireCount == 4)
		{
			// 4번재 총알이야? 다시 0으로 
			mFireCount = 0;

			Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
			Bullet->SetBulletCollisionProfile("MonsterAttack");
			Bullet->SetWorldScale(50.f, 50.f);
			Bullet->SetWorldRotation(GetWorldRotation());
			Bullet->AddWorldRotationZ(45.f);
			Bullet->SetWorldPos(GetWorldPosition());

			Bullet->SetLifeTime(2.f);

			Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
			Bullet->SetBulletCollisionProfile("MonsterAttack");
			Bullet->SetWorldScale(50.f, 50.f);
			Bullet->SetWorldRotation(GetWorldRotation());
			Bullet->AddWorldRotationZ(-45.f);
			Bullet->SetWorldPos(GetWorldPosition());

			Bullet->SetLifeTime(2.f);
		}
	}

	return S_OK;
}

HRESULT CGunnerMonster::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CGunnerMonster::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	return S_OK;
}

HRESULT CGunnerMonster::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	//if (Engine::CImGui::Get_Instance()->GetRunImGui() == TRUE)
	//{
	//	ImGui::Begin("GunnerMonster Info");
	//	ImGui::Text("GunnerMonster HP : %d", mHP);
	//	ImGui::End();
	//}


	return S_OK;
}
