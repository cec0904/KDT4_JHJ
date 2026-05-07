#include "pch.h"
#include "CMonsterObject.h"
#include <Engine/CSharedPtr.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CScene.h>

USINGNAMESPACE(Engine)

CMonster::CMonster()
{
}

CMonster::CMonster(const CMonster& Prototype)
{
}

CMonster::CMonster(CMonster&& Prototype) noexcept
{
}

CMonster::~CMonster()
{
}

BOOL CMonster::Init()
{
	CSceneObject::Init();
	mRoot = CreateComponent<Engine::CStaticMeshComponent>();
	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");
	SetRootComponent(mRoot);

	mRoot->SetWorldScale(100.0f, 100.0f, 1.5f);

	return TRUE;
}

HRESULT CMonster::Update(float DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	CSceneObject::Update(DeltaTime);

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

		CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
		Bullet->SetWorldScale(50.f, 50.f);
		Bullet->SetWorldRotation(GetWorldRotation());
		Bullet->SetWorldPos(GetWorldPosition());

		Bullet->SetLifeTime(2.f);
	}

	// 숙제
	// 몬스터가 발사하다가 4번째 탄은 산탄으로 발사하기  45각도 3발 산탄 


	return S_OK;
}
