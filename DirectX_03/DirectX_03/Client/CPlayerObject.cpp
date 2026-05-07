#include "pch.h"
#include "CPlayerObject.h"
#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include "CTornadoBullet.h"
//#include "CTalonBullet.h"

USINGNAMESPACE(Client)

CPlayerObject::CPlayerObject()
	: CSceneObject()
{

}

CPlayerObject::CPlayerObject(const CPlayerObject& Prototype)
	: CSceneObject(Prototype)
{

}

CPlayerObject::CPlayerObject(CPlayerObject&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CPlayerObject::~CPlayerObject()
{

}

BOOL CPlayerObject::Init()
{
	// 게임 매니져 -> 씬매니져를 통해 -> 현재 씬을 실행시키고
	// 씬에서는 씬에 포함된 오브젝트들을 전부 순회하면서 시점 함수들을 호출해준다. 
	// 오브젝트들은 본인의 루트 컴포넌트를 호출해주면 
	// 루트 컴포넌트는 자식 컴포넌트들을 호출해준다. 

	// 컴포넌트 하나 등록해줄거다 .
	mRoot = CreateComponent<Engine::CStaticMeshComponent>();

	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");

	mRoot->SetWorldPos(0.f, 0.f, 5.5f);
	SetRootComponent(mRoot);

	// 위성 만들기
	mRotationPivot = CreateComponent<Engine::CSceneComponent>();

	mSub = CreateComponent<Engine::CStaticMeshComponent>();

	mRoot->AddChild(mRotationPivot);
	mRotationPivot->AddChild(mSub);

	// 위성 1 만들기
	mSub->SetMesh("CenterRect");
	mSub->SetShader("ColorMeshShader");
	mSub->SetRelativePos(-2.0f, 0.0f, 0.0f);
	mSub->SetRelativeScale(0.5f, 0.5f, 1.0f);


	// 위성 2 만들기
	mSub2 = CreateComponent<Engine::CStaticMeshComponent>();
	mRotationPivot->AddChild(mSub2);

	mSub2->SetMesh("CenterRect");
	mSub2->SetShader("ColorMeshShader");
	mSub2->SetRelativePos(+2.0f, 0.0f, 0.0f);
	mSub2->SetRelativeScale(0.5f, 0.5f, 1.0f);



	//입력
	m_Scene->GetInput()->AddBindKey("MoveUp", 'W');
	m_Scene->GetInput()->AddBindKey("MoveDown", 'S');

	m_Scene->GetInput()->AddBindFunction("MoveUp", EInputType::HOLD, this, &CPlayerObject::MoveUp);
	m_Scene->GetInput()->AddBindFunction("MoveDown", EInputType::HOLD, this, &CPlayerObject::MoveDown);

	/*m_Scene->GetInput()->AddBindKey("MoveLeft", 'A');
	m_Scene->GetInput()->AddBindKey("MoveRight", 'D');

	m_Scene->GetInput()->AddBindFunction("MoveLeft", EInputType::HOLD, this, &CPlayerObject::MoveLeft);
	m_Scene->GetInput()->AddBindFunction("MoveRight", EInputType::HOLD, this, &CPlayerObject::MoveRight);*/

	//회전
	m_Scene->GetInput()->AddBindKey("RotationZ", 'E');
	m_Scene->GetInput()->AddBindKey("RotationZInv", 'Q');

	m_Scene->GetInput()->AddBindFunction("RotationZ", EInputType::HOLD, this, &CPlayerObject::RoationZ);
	m_Scene->GetInput()->AddBindFunction("RotationZInv", EInputType::HOLD, this, &CPlayerObject::RoationZInv);

	// 발사
	m_Scene->GetInput()->AddBindKey("Fire", VK_SPACE);

	m_Scene->GetInput()->AddBindFunction("Fire", EInputType::DOWN, this, &CPlayerObject::Fire);

	// 스킬
	m_Scene->GetInput()->AddBindKey("Skill1", VK_NUMPAD1);
	m_Scene->GetInput()->AddBindFunction("Skill1", EInputType::HOLD, this, &CPlayerObject::Skill1);
	m_Scene->GetInput()->AddBindFunction("Skill1", EInputType::UP, this, &CPlayerObject::Skill1Fire);

	m_Scene->GetInput()->AddBindKey("Skill2", VK_NUMPAD2);
	m_Scene->GetInput()->AddBindFunction("Skill2", EInputType::DOWN, this, &CPlayerObject::Skill2);

	m_Scene->GetInput()->AddBindKey("Skill3", VK_NUMPAD3);
	m_Scene->GetInput()->AddBindFunction("Skill3", EInputType::DOWN, this, &CPlayerObject::Skill3);

	m_Scene->GetInput()->AddBindKey("Skill4", VK_NUMPAD4);
	m_Scene->GetInput()->AddBindFunction("Skill4", EInputType::DOWN, this, &CPlayerObject::Skill4);

	m_Scene->GetInput()->AddBindKey("Skill5", VK_NUMPAD5);
	m_Scene->GetInput()->AddBindFunction("Skill5", EInputType::DOWN, this, &CPlayerObject::Skill5);


	/*
	* 스킬 4
	* 돌아가는 위성의 범위를 늘렸다가 몇초후 다시 되돌아 오는 것.
	* 가능하면 위성의 속도도 늘렸다가 줄이기
	* 
	* 스킬 5
	* 롤 탈론 궁극기 만들기
	* 플레이어 기준으로 8방향으로 총알을 발사하고,  해당 총알이 몇초 돌다가 플레이어에게 다시 되돌아오는 부매랑 기능
	*/

	return TRUE;
}

HRESULT CPlayerObject::Update(float DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	FVector3D Rot = mRotationPivot->GetRelativeRotation();

	Rot.z += DeltaTime * 180.f;
	mRotationPivot->SetRelativeRotationZ(Rot.z);

	if (mSkill3Enalbe == TRUE)
	{
		CPlayerObject::Skill3FireUpdate(DeltaTime);
	}

	if (mSkill4Enalbe == TRUE)
	{
		CPlayerObject::Skill4FireUpdate(DeltaTime);
	}

	if (mSkill5Enalbe == TRUE)
	{
		CPlayerObject::Skill5FireUpdate(DeltaTime);
	}

	return S_OK;
}

void CPlayerObject::MoveUp(float DeltaTime)
{
	Engine::FVector3D Pos = mRootComponent->GetWorldPosition();
	//Engine::FVector3D Dir = { 0.f, 1.f, 0.f };

	Engine::FVector3D Dir = mRootComponent->GetAxis(EAxis::Y);

	mRootComponent->SetWorldPos(Pos + Dir * DeltaTime);
}

void CPlayerObject::MoveDown(float DeltaTime)
{
	Engine::FVector3D Pos = mRootComponent->GetWorldPosition();
	Engine::FVector3D Dir = { 1.f, -1.f, 0.f };

	//Engine::FVector3D Dir = mRootComponent->GetAxis(EAxis::DOWN_Y);

	mRootComponent->SetWorldPos(Pos + Dir * DeltaTime);
}

void CPlayerObject::RoationZ(float DeltaTime)
{
	Engine::FVector3D Rot = mRootComponent->GetWorldRotation();
	mRootComponent->SetWorldRotationZ(Rot.z + -90.f * DeltaTime);
}

void CPlayerObject::RoationZInv(float DeltaTime)
{
	Engine::FVector3D Rot = mRootComponent->GetWorldRotation();
	mRootComponent->SetWorldRotationZ(Rot.z + 90.f * DeltaTime);
}

void CPlayerObject::Fire(float DeltaTime)
{
	// 여기서 총알을 만들 것이고,
	CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");

	CSceneComponent* Root =  Bullet->GetRootComponent();

	// 총알의 시작 위치 == 나의 월드 위치!
	Root->SetWorldPos(mRootComponent->GetWorldPosition());
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());
	Bullet->SetLifeTime(2.0f);

}

void CPlayerObject::Skill1(float DeltaTime)
{
	//스킬을 누르는 동안 
	if (!mSkill1Object)
	{
		//발사할 총알을 만든다. 
		mSkill1Object = m_Scene->CreateObj<CBulletObject>("Skill1Bullet");
		mSkill1Object->SetBulletSpeed(0.f);
	}

	CSceneComponent* Root = mSkill1Object->GetRootComponent();
	Root->SetWorldPos(mRootComponent->GetWorldPosition() + mRootComponent->GetAxis(EAxis::Y));
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());

	FVector3D Scale = Root->GetWorldScale();

	Scale.x += 2.f * DeltaTime;
	Scale.y += 2.f * DeltaTime;

	if (Scale.x >= 4.f)
	{
		Scale.x = 4.f;
	}

	if (Scale.y >= 4.f)
	{
		Scale.y = 4.f;
	}

	mSkill1Object->GetRootComponent()->SetWorldScale(Scale);
}

void CPlayerObject::Skill1Fire(float DeltaTime)
{
	mSkill1Object->SetBulletSpeed(2.f);
	mSkill1Object = nullptr;
}

void CPlayerObject::Skill2(float DeltaTime)
{
	// 여기서 총알을 만들 것이고,
	CTornadoBullet* Bullet = m_Scene->CreateObj<CTornadoBullet>("TonadoBullet");

	CSceneComponent* Root = Bullet->GetRootComponent();

	// 총알의 시작 위치 == 나의 월드 위치!
	Root->SetWorldPos(mRootComponent->GetWorldPosition());
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());
	Bullet->SetBulletSpeed(5.0f);
	Bullet->SetLifeTime(1.0f);
}

void CPlayerObject::Skill3(float DeltaTime)
{
	//스킬이 발동중이니 ?
	if (!mSkill3Enalbe)
	{
		mSkill3Enalbe = true;
		mSkill3Time = 3.f;
		mSkill3TimeAcc = 0.f;
		mSkill3Interval = 0.2;
	}
}

void CPlayerObject::Skill3FireUpdate(float DeltaTime)
{
	mSkill3TimeAcc += DeltaTime;

	if (mSkill3TimeAcc >= mSkill3Interval)
	{
		mSkill3TimeAcc -= mSkill3Interval;

		//총알을 발사한다. 
		CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");

		CSceneComponent* Root = Bullet->GetRootComponent();
		//총알의 시작 위치 == 내 월드 위치
		Root->SetWorldPos(mSub->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Bullet->SetLifeTime(2.f);
		Bullet->SetBulletSpeed(1.5f);

		Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
		Root = Bullet->GetRootComponent();
		//총알의 시작 위치 == 내 월드 위치
		Root->SetWorldPos(mSub2->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Bullet->SetLifeTime(2.f);
		Bullet->SetBulletSpeed(1.5f);
	}

	mSkill3Time -= DeltaTime;

	if (mSkill3Time <= 0.f)
	{
		mSkill3Enalbe = false;
	}

}

void CPlayerObject::Skill4(float DeltaTime)
{
	//스킬이 발동중이니 ?
	if (!mSkill4Enalbe)
	{
		mSkill4Enalbe = true;
		mSkill4Time = 3.f;
		mSkill4TimeAcc = 0.f;
		// mSkill4Interval은 더 이상 사용되지 않습니다.
	}
}

void CPlayerObject::Skill4FireUpdate(float DeltaTime)
{
	mSkill4TimeAcc += DeltaTime;

	const float halfTime = mSkill4Time / 2.0f;
	float alpha = 0.f;

	// 확장 및 가속 구간
	if (mSkill4TimeAcc <= halfTime)
	{
		alpha = mSkill4TimeAcc / halfTime;
	}
	// 축소 및 감속 구간
	else
	{
		alpha = 1.0f - (mSkill4TimeAcc - halfTime) / halfTime;
	}

	// Lerp를 사용하여 위치를 부드럽게 변경
	const float startX1 = -2.0f, endX1 = -5.0f;
	const float startX2 = 2.0f, endX2 = 5.0f;

	float newX1 = startX1 + (endX1 - startX1) * alpha;
	float newX2 = startX2 + (endX2 - startX2) * alpha;

	mSub->SetRelativePos(newX1, 0.0f, 0.0f);
	mSub2->SetRelativePos(newX2, 0.0f, 0.0f);

	// Lerp를 사용하여 회전 속도를 부드럽게 변경
	const float startRotSpeed = 30.f;
	const float endRotSpeed = 30.f;
	float currentRotSpeed = startRotSpeed + (endRotSpeed - startRotSpeed) * alpha;

	FVector3D Rot = mRotationPivot->GetRelativeRotation();
	Rot.z += DeltaTime * currentRotSpeed;
	mRotationPivot->SetRelativeRotationZ(Rot.z);


	if (mSkill4TimeAcc >= mSkill4Time)
	{
		// 스킬 종료 시 위치와 회전 속도를 초기값으로 복원
		mSub->SetRelativePos(-2.0f, 0.0f, 0.0f);
		mSub2->SetRelativePos(2.0f, 0.0f, 0.0f);
		mSkill4Enalbe = false;
	}
}

void CPlayerObject::Skill5(float DeltaTime)
{
	if (mSkill5Enalbe)
		return;

	if (!mSkill5Group)
	{
		mSkill5Group = CreateComponent<Engine::CSceneComponent>();
		mRoot->AddChild(mSkill5Group);
	}

	// 그룹은 플레이어에 붙어있다고 가정: 상대 위치 0으로 고정
	mSkill5Group->SetRelativePos(0.f, 0.f, 0.f);
	mSkill5Group->SetRelativeRotationZ(0.f);

	// 최초 1회 8개 메쉬 구성
	if (mSkill5Meshes.size() != 8)
	{
		mSkill5Meshes.clear();
		mSkill5Meshes.reserve(8);
		for (int i = 0; i < 8; ++i)
		{
			auto mesh = CreateComponent<Engine::CStaticMeshComponent>();
			mesh->SetMesh("CenterRect");
			mesh->SetShader("ColorMeshShader");
			mesh->SetWorldScale(0.5f, 0.5f, 1.0f);
			mSkill5Group->AddChild(mesh);   // 반드시 부모에 부착
			mesh->SetEnable(FALSE);
			mSkill5Meshes.push_back(mesh);
		}
	}

	const int count = 8;
	mSkill5Dirs.resize(count);
	mSkill5Dists.assign(count, 0.f);
	mSkill5HoldAcc.assign(count, 0.f);
	mSkill5States.assign(count, 0);
	mSkill5RotZ.assign(count, 0.f);

	for (int i = 0; i < count; ++i)
	{
		const float angleDeg = (360.0f / count) * i;
		const float angleRad = angleDeg * 3.1415926535f / 180.0f;
		mSkill5Dirs[i] = Engine::FVector3D(std::cos(angleRad), std::sin(angleRad), 0.f);

		auto& mesh = mSkill5Meshes[i];
		// 그룹 기준 원점에서 시작
		mesh->SetRelativePos(0.f, 0.f, 0.f);
		mesh->SetRelativeRotationZ(0.f);
		mesh->SetEnable(TRUE);
	}

	mSkill5Enalbe = TRUE;
	mSkill5TimeAcc = 0.0f;
}

void CPlayerObject::Skill5FireUpdate(float DeltaTime)
{
	if (!mSkill5Enalbe)
		return;

	// 그룹은 플레이어에 종속되어 있으므로 별도 월드 이동 불필요(상대 0 유지)
	bool anyActive = false;

	for (int i = 0; i < (int)mSkill5Meshes.size(); ++i)
	{
		auto& mesh = mSkill5Meshes[i];
		if (!mesh || !mesh->IsEnable())
			continue;

		anyActive = true;

		switch (mSkill5States[i])
		{
		case 0: // 확장
			mSkill5Dists[i] += mSkill5ExpandSpeed * DeltaTime;
			if (mSkill5Dists[i] >= mSkill5MaxDist)
			{
				mSkill5Dists[i] = mSkill5MaxDist;
				mSkill5States[i] = 1;
				mSkill5HoldAcc[i] = 0.f;
			}
			break;
		case 1: // 유지
			mSkill5HoldAcc[i] += DeltaTime;
			if (mSkill5HoldAcc[i] >= mSkill5HoldTime)
			{
				mSkill5States[i] = 2;
			}
			break;
		case 2: // 복귀
			mSkill5Dists[i] -= mSkill5ReturnSpeed * DeltaTime;
			if (mSkill5Dists[i] <= 0.1f)
			{
				mesh->SetEnable(FALSE);
				continue;
			}
			break;
		}

		// 그룹 기준 상대 위치로 방사형 갱신
		const Engine::FVector3D local = mSkill5Dirs[i] * mSkill5Dists[i];
		mesh->SetRelativePos(local.x, local.y, 0.0f);

		// 자체 회전
		mSkill5RotZ[i] += mSkill5SpinSpeed * DeltaTime;
		mesh->SetRelativeRotationZ(mSkill5RotZ[i]);
	}

	if (!anyActive)
	{
		mSkill5Enalbe = FALSE;
		// 메쉬는 재사용(다음 발동 때 Enable만 ON)
	}
}


