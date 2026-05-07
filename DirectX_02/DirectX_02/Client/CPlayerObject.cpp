#include "pch.h"
#include "CPlayerObject.h"
#include <Engine/CStaticMeshComponent.h>

#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CShader.h>
//#include <Engine/CCameraComponent.h>
#include "Client_Enum.h"
#include "CTornadoBullet.h"
#include "CTalonBullet.h"
#include "CGravityBullet.h"
#include "CKnockbackBullet.h"

#include "CMonsterObject.h"
#include "CElfMonsterObject.h"
#include "CGoblinMonsterObject.h"
#include <Engine/CScene.h>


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
	mMovement = CreateComponent<Engine::CMovementComponent>();
	mRotation = CreateComponent<CRotationComponent>();

	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");

	mRoot->SetWorldPos(0.f, 0.f, 0.0f);
	mRoot->SetWorldScale(100.f, 100.f, 0.f);
	SetRootComponent(mRoot);

	//mRoot->AddChild(mCamera);
	//mCamera->SetRelativePos(0.f, 0.f, -5.5f);

	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(500.f);

	mRotation->SetUpdateComponent(mRoot);

	//m_Scene->GetCameraManager()->SetViewTarget(mCamera);

	// 카메라
	mCamera = CreateComponent<Engine::CCameraComponent>();
	mCamera->SetProjectionType(eCameraProjectionType::Orthographic);
	mRoot->AddChild(mCamera);



	// 위성 만들기
	mRotationPivot = CreateComponent<Engine::CSceneComponent>();

	mSub = CreateComponent<Engine::CStaticMeshComponent>();

	mRoot->AddChild(mRotationPivot);
	mRotationPivot->AddChild(mSub);

	// 위성 1 만들기
	mSub->SetMesh("CenterRect");
	mSub->SetShader("ColorMeshShader");
	mSub->SetRelativePos(-200.0f, 0.0f, 0.0f);
	mSub->SetRelativeScale(0.5f, 0.5f, 1.0f);


	// 위성 2 만들기
	mSub2 = CreateComponent<Engine::CStaticMeshComponent>();
	mRotationPivot->AddChild(mSub2);

	mSub2->SetMesh("CenterRect");
	mSub2->SetShader("ColorMeshShader");
	mSub2->SetRelativePos(+200.0f, 0.0f, 0.0f);
	mSub2->SetRelativeScale(0.5f, 0.5f, 1.0f);

	//입력
	m_Scene->GetInput()->AddBindKey("MoveUp", VK_UP);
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

	// 같이 입력할 때
	m_Scene->GetInput()->ChangeKeyCtrl("Skill1", true);

	m_Scene->GetInput()->AddBindFunction("Skill1", EInputType::HOLD, this, &CPlayerObject::Skill1);
	m_Scene->GetInput()->AddBindFunction("Skill1", EInputType::UP, this, &CPlayerObject::Skill1Fire);

	m_Scene->GetInput()->AddBindKey("Skill2", VK_NUMPAD2);
	m_Scene->GetInput()->AddBindFunction("Skill2", EInputType::HOLD, this, &CPlayerObject::Skill2);

	m_Scene->GetInput()->AddBindKey("Skill3", VK_NUMPAD3);
	m_Scene->GetInput()->AddBindFunction("Skill3", EInputType::DOWN, this, &CPlayerObject::Skill3);

	m_Scene->GetInput()->AddBindKey("Skill4", VK_NUMPAD4);
	m_Scene->GetInput()->AddBindFunction("Skill4", EInputType::DOWN, this, &CPlayerObject::Skill4);

	m_Scene->GetInput()->AddBindKey("Skill5", VK_NUMPAD5);
	m_Scene->GetInput()->AddBindFunction("Skill5", EInputType::DOWN, this, &CPlayerObject::Skill5);

	m_Scene->GetInput()->AddBindKey("Skill6", VK_NUMPAD6);
	m_Scene->GetInput()->AddBindFunction("Skill6", EInputType::DOWN, this, &CPlayerObject::Skill6);

	m_Scene->GetInput()->AddBindKey("Skill7", VK_NUMPAD7);
	m_Scene->GetInput()->AddBindFunction("Skill7", EInputType::DOWN, this, &CPlayerObject::Skill7);

	m_Scene->GetInput()->AddBindKey("Skill8", VK_NUMPAD8);
	m_Scene->GetInput()->AddBindFunction("Skill8", EInputType::DOWN, this, &CPlayerObject::Skill8);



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

HRESULT CPlayerObject::Update(FLOAT DeltaTime)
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

HRESULT CPlayerObject::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CPlayerObject::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	
	ImGui::Begin("Player Info");

	ImGui::Text("PlayerHP = %d", mPlayerHp);
	//ImGui::Text("PlayerPos")

	ImGui::End();

	//std::cout << "플레이어 HP" << mPlayerHp << std::endl;

	return S_OK;
}

HRESULT CPlayerObject::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

void CPlayerObject::MoveUp(float DeltaTime)
{
	//Engine::FVector3D Pos = mRootComponent->GetWorldPosition();
	////Engine::FVector3D Dir = { 0.f, 1.f, 0.f };

	//Engine::FVector3D Dir = mRootComponent->GetAxis(EAxis::Y);

	//mRootComponent->SetWorldPos(Pos + Dir * DeltaTime * 3.0f);

	mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y));
#if defined(_DEBUG)
	COUT("위로 이동 중..")
#endif
}

void CPlayerObject::MoveDown(float DeltaTime)
{
	//Engine::FVector3D Pos = mRootComponent->GetWorldPosition();
	////Engine::FVector3D Dir = { 0.0f, -1.0f, 0.0f };

	//Engine::FVector3D Dir = mRootComponent->GetAxis(EAxis::Y);

	//mRootComponent->SetWorldPos(Pos + Dir * DeltaTime * -3.0f);

	mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y) * -1);
#if defined(_DEBUG)
	COUT("아래로 이동 중..")
#endif
}

void CPlayerObject::RoationZ(float DeltaTime)
{
	/*Engine::FVector3D Rot = mRootComponent->GetWorldRotation();
	mRootComponent->SetWorldRotationZ(Rot.z + -90.f * DeltaTime);*/

	mRotation->AddMoveZ(-90.f);
#if defined(_DEBUG)
	COUT("오른쪽으로 회전 중..")
#endif
}

void CPlayerObject::RoationZInv(float DeltaTime)
{
	/*Engine::FVector3D Rot = mRootComponent->GetWorldRotation();
	mRootComponent->SetWorldRotationZ(Rot.z + 90.f * DeltaTime);*/

	mRotation->AddMoveZ(90.f);
#if defined(_DEBUG)
	COUT("왼쪽으로 회전 중..")
#endif
}

#pragma region 기본 발사
void CPlayerObject::Fire(float DeltaTime)
{
	// 여기서 총알을 만들 것이고,
	CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");

	CSceneComponent* Root = Bullet->GetRootComponent();

	// 총알의 시작 위치 == 나의 월드 위치!
	Root->SetWorldPos(mRootComponent->GetWorldPosition());
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());
	Bullet->SetLifeTime(2.0f);
#if defined(_DEBUG)
	COUT("기본 발사..")
#endif
}
#pragma endregion 기본 발사

#pragma region 스킬 1번
void CPlayerObject::Skill1(float DeltaTime)
{
	//스킬을 누르는 동안 
	if (!mSkill1Object)
	{
		//발사할 총알을 만든다. 
		mSkill1Object = m_Scene->CreateObj<CBulletObject>("Skill1Bullet");
		mSkill1Object->SetBulletSpeed(0.f);
	}

	Engine::CSceneComponent* Root = mSkill1Object->GetRootComponent();
	Root->SetWorldPos(mRootComponent->GetWorldPosition() + mRootComponent->GetAxis(EAxis::Y));
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());

	Engine::FVector3D Scale = Root->GetWorldScale();

	Scale.x += 100.f * DeltaTime;
	Scale.y += 100.f * DeltaTime;

	if (Scale.x >= 400.f)
	{
		Scale.x = 400.f;
	}

	if (Scale.y >= 400.f)
	{
		Scale.y = 400.f;
	}

	mSkill1Object->GetRootComponent()->SetWorldScale(Scale);

#if defined(_DEBUG)
	COUT("마관광살포..")
#endif
}

void CPlayerObject::Skill1Fire(float DeltaTime)
{
	mSkill1Object->SetBulletSpeed(200.f);
	mSkill1Object = nullptr;
}
#pragma endregion 스킬 1번

#pragma region 스킬 2번
void CPlayerObject::Skill2(float DeltaTime)
{
	// 여기서 총알을 만들 것이고,
	CTornadoBullet* Bullet = m_Scene->CreateObj<CTornadoBullet>("TonadoBullet");

	Engine::CSceneComponent* Root = Bullet->GetRootComponent();

	// 총알의 시작 위치 == 나의 월드 위치!
	Root->SetWorldPos(mRootComponent->GetWorldPosition());
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());
	Bullet->SetBulletSpeed(200.0f);
	Bullet->SetLifeTime(3.0f);
#if defined(_DEBUG)
	COUT("롯데 스크류바 포..")
#endif
}
#pragma endregion 스킬 2번

#pragma region 스킬 3번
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
#if defined(_DEBUG)
	COUT("위성들 공격...")
#endif
}

void CPlayerObject::Skill3FireUpdate(float DeltaTime)
{
	mSkill3TimeAcc += DeltaTime;

	if (mSkill3TimeAcc >= mSkill3Interval)
	{
		mSkill3TimeAcc -= mSkill3Interval;

		//총알을 발사한다. 
		CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");

		Engine::CSceneComponent* Root = Bullet->GetRootComponent();
		//총알의 시작 위치 == 내 월드 위치
		Root->SetWorldPos(mSub->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Bullet->SetLifeTime(10.f);
		Bullet->SetBulletSpeed(100.0f);

		Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
		Root = Bullet->GetRootComponent();
		//총알의 시작 위치 == 내 월드 위치
		Root->SetWorldPos(mSub2->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Bullet->SetLifeTime(10.f);
		Bullet->SetBulletSpeed(100.5f);
	}

	mSkill3Time -= DeltaTime;

	if (mSkill3Time <= 0.f)
	{
		mSkill3Enalbe = false;
	}

}
#pragma endregion 스킬 3번

#pragma region 스킬 4번
void CPlayerObject::Skill4(float DeltaTime)
{
	//스킬이 발동중이니 ?
	if (mSkill4Enalbe == false)
	{
		mSkill4Enalbe = true;
		mSkill4Time = 3.f;
		mSkill4TimeAcc = 0.f;
	}
#if defined(_DEBUG)
	COUT("회전 회오리~")
#endif
}

void CPlayerObject::Skill4FireUpdate(float DeltaTime)
{
	mSkill4TimeAcc += DeltaTime;

	CONST FLOAT fHalfTime = mSkill4Time / 2.0f;
	FLOAT fAlpha(0.0f);

	if (mSkill4TimeAcc <= fHalfTime)
	{
		fAlpha = mSkill4TimeAcc / fHalfTime;
	}
	else
	{
		fAlpha = 1.0f - ((mSkill4TimeAcc - fHalfTime) / fHalfTime);
	}

	CONST FLOAT fStartX1 = -200.0f;
	CONST FLOAT	fEndX1 = -500.0f;

	CONST FLOAT fStartX2 = 200.0f;
	CONST FLOAT fEndX2 = +500.0f;

#if defined(_DEBUG)
	FLOAT fNewX1 = std::lerp(fStartX1, fEndX1, fAlpha);
	FLOAT fNewX2 = std::lerp(fStartX2, fEndX2, fAlpha);
#else
	FLOAT fNewX1 = fStartX1 + (fEndX1 - fStartX1) * fAlpha;
	FLOAT fNewX2 = fStartX2 + (fEndX2 - fStartX2) * fAlpha;
#endif
	

	mSub->SetRelativePos(fNewX1, 0.0f, 0.0f);
	mSub2->SetRelativePos(fNewX2, 0.0f, 0.0f);

	FVector3D Rot = mRotationPivot->GetRelativeRotation();

	Rot.z += DeltaTime * 90.0f;
	mRotationPivot->SetRelativeRotationZ(Rot.z);

	if (mSkill4TimeAcc >= mSkill4Time)
	{
		mSub->SetRelativePos(-200.0f, 0.0f, 0.0f);
		mSub2->SetRelativePos(200.0f, 0.0f, 0.0f);
		mSkill4Enalbe = false;
	}
}
#pragma endregion 스킬 4번

#pragma region 스킬 5번
void CPlayerObject::Skill5(float DeltaTime)
{
	if (mSkill5Enalbe)
	{
		return;
	}

	if (nullptr == mSkill5Pivot)
	{
		mSkill5Pivot = CreateComponent<Engine::CSceneComponent>();
		mRoot->AddChild(mSkill5Pivot);
	}

	// 그룹은 플레이어에 붙어있다고 가정: 상대 위치 0으로 고정
	mSkill5Pivot->SetRelativePos(0.f, 0.f, 0.f);
	mSkill5Pivot->SetRelativeRotationZ(0.f);

	// 최초 1회 8개 메쉬 구성
	if (mSkill5Meshes.size() != 8)
	{
		mSkill5Meshes.clear();
		mSkill5Meshes.reserve(8);

		for (size_t x = 0; x < 8; ++x)
		{
			CSharedPtr<Engine::CStaticMeshComponent> mesh = CreateComponent<Engine::CStaticMeshComponent>();
			mesh->SetMesh("CenterRect");
			mesh->SetShader("ColorMeshShader");
			mesh->SetWorldScale(0.5f, 0.5f, 1.0f);
			mSkill5Pivot->AddChild(mesh);   // 반드시 부모에 부착
			mesh->SetEnable(FALSE);
			mSkill5Meshes.push_back(mesh);
		}
	}

	CONST INT Count = 8;
	mSkill5Dirs.resize(Count);
	mSkill5Dists.assign(Count, 0.f);
	mSkill5HoldAcc.assign(Count, 0.f);
	mSkill5States.assign(Count, BS_EXTEND);
	mSkill5RotZ.assign(Count, 0.f);

	for (size_t x = 0; x < Count; ++x)
	{
		CONST FLOAT angleDeg = (360.0f / Count) * x;
		CONST FLOAT angleRad = (angleDeg * (XM_PI / 180.0f));
		mSkill5Dirs[x] = Engine::FVector3D(std::cosf(angleRad), std::sinf(angleRad), 0.f);

		CSharedPtr<Engine::CStaticMeshComponent>& mesh = mSkill5Meshes[x];
		// 그룹 기준 원점에서 시작
		mesh->SetRelativePos(0.f, 0.f, 0.f);
		mesh->SetRelativeRotationZ(0.f);
		mesh->SetEnable(TRUE);
	}

	mSkill5Enalbe = TRUE;
	mSkill5TimeAcc = 0.0f;
#if defined(_DEBUG)
	COUT("내가 만든 닌자 스킬")
#endif
}

void CPlayerObject::Skill5FireUpdate(float DeltaTime)
{
	if (false == mSkill5Enalbe)
	{
		return;
	}

	bool anyActive = false;

	for (size_t x = 0; x < mSkill5Meshes.size(); ++x)
	{
		CSharedPtr<Engine::CStaticMeshComponent>& mesh = mSkill5Meshes[x];
		if (nullptr == mesh || false == mesh->IsEnable())
		{
			continue;
		}

		switch (mSkill5States[x])
		{
		case eBLADESTATUS::BS_EXTEND: // 확장
			mSkill5Dists[x] += mSkill5ExpandSpeed * DeltaTime;
			if (mSkill5Dists[x] >= mSkill5MaxDist)
			{
				mSkill5Dists[x] = mSkill5MaxDist;
				mSkill5States[x] = eBLADESTATUS::BS_MAINTAIN;
				mSkill5HoldAcc[x] = 0.0f;
			}
			break;
		case eBLADESTATUS::BS_MAINTAIN: // 유지
			mSkill5HoldAcc[x] += DeltaTime;
			if (mSkill5HoldAcc[x] >= mSkill5HoldTime)
			{
				mSkill5States[x] = eBLADESTATUS::BS_RETUEN;
			}
			break;
		case eBLADESTATUS::BS_RETUEN: // 복귀
			mSkill5Dists[x] -= mSkill5ReturnSpeed * DeltaTime;
			if (mSkill5Dists[x] <= 0.1f)
			{
				mesh->SetEnable(FALSE);
				continue;
			}
			break;
		}

		// 그룹 기준 상대 위치로 방사형 갱신
		const Engine::FVector3D local = mSkill5Dirs[x] * mSkill5Dists[x];
		mesh->SetRelativePos(local.x, local.y, 0.0f);

		// 자체 회전
		mSkill5RotZ[x] += mSkill5SpinSpeed * DeltaTime;
		mesh->SetRelativeRotationZ(mSkill5RotZ[x]);

		// 이 프레임에 여전히 살아있는 메쉬가 있음
		anyActive = true;
	}

	if (false == anyActive)
	{
		mSkill5Enalbe = FALSE;
	}
}
#pragma endregion 스킬 5번

#pragma region 스킬 6번
void CPlayerObject::Skill6(float DeltaTime)
{
	FVector3D Dir = mRoot->GetAxis(EAxis::Y);
	FVector3D Rot = mRoot->GetWorldRotation();

	FMatrix matRot;
	matRot.RotationZ(45.f);

	for (int i = 0; i < 8; ++i)
	{
		CTalonBullet* Bullet = m_Scene->CreateObj<CTalonBullet>("TalonBullet");

		CSceneComponent* Root = Bullet->GetRootComponent();
		FVector3D Pos = mRoot->GetWorldPosition();
		Root->SetWorldPos(Pos + Dir);
		Root->SetWorldRotation(Rot);
		Root->SetWorldScale(50.f, 50.f, 1.f);

		Rot.z += 45;

		Dir = Dir.TransformNormal(matRot);
		Dir.Normalize();
		Bullet->SetTarget(this);
	}
#if defined(_DEBUG)
	COUT("선생님 닌자 스킬")
#endif
#pragma endregion 스킬 6번 [강사님이 만드신 닌자(?)]]




}
#pragma region 스킬 7번 중력탄(몬스터 끌어들이기)
void CPlayerObject::Skill7(float DeltaTime)
{
	FVector3D Dir = mRoot->GetAxis(EAxis::Y);
	FVector3D Rot = mRoot->GetWorldRotation();

	FMatrix matRot;
	matRot.RotationZ(45.f);

	CGoblinMonsterObject* TargetGoblin = dynamic_cast<CGoblinMonsterObject*>(m_Scene->FindObjectByName("GoblinMonster"));
	CElfMonsterObject* TargetElf = dynamic_cast<CElfMonsterObject*>(m_Scene->FindObjectByName("ElfMonster"));

	for (int i = 0; i < 1; ++i)
	{
		CGravityBullet* Bullet = m_Scene->CreateObj<CGravityBullet>("GravityBullet");

		CSceneComponent* Root = Bullet->GetRootComponent();
		FVector3D Pos = mRoot->GetWorldPosition();
		Root->SetWorldPos(Pos + Dir);
		Root->SetWorldRotation(Rot);
		Root->SetWorldScale(50.f, 50.f, 1.f);

		// 다음 방향으로 회전
		Rot.z += 45.f;
		Dir = Dir.TransformNormal(matRot);
		Dir.Normalize();

		// 타깃 세팅: 존재할 때만 설정 (nullptr이어도 총알은 계속 생성)
		if (TargetGoblin) 
			TargetGoblin->SetGrvitiyTarget(Bullet);

		if (TargetElf)    
			TargetElf->SetGrvitiyTarget(Bullet);
	}
}
void CPlayerObject::Skill7FireUpdate(float DeltaTime)
{

}
void CPlayerObject::Skill8(float DeltaTime)
{
	FVector3D Dir = mRoot->GetAxis(EAxis::Y);
	FVector3D Rot = mRoot->GetWorldRotation();

	FMatrix matRot;
	matRot.RotationZ(45.f);

	CGoblinMonsterObject* TargetGoblin = dynamic_cast<CGoblinMonsterObject*>(m_Scene->FindObjectByName("GoblinMonster"));
	CElfMonsterObject* TargetElf = dynamic_cast<CElfMonsterObject*>(m_Scene->FindObjectByName("ElfMonster"));

	for (int i = 0; i < 1; ++i)
	{
		CKnockbackBullet* Bullet = m_Scene->CreateObj<CKnockbackBullet>("NunckBackBullet");

		CSceneComponent* Root = Bullet->GetRootComponent();
		FVector3D Pos = mRoot->GetWorldPosition();
		Root->SetWorldPos(Pos + Dir);
		Root->SetWorldRotation(Rot);
		Root->SetWorldScale(50.f, 50.f, 1.f);

		// 다음 방향으로 회전
		Rot.z += 45.f;
		Dir = Dir.TransformNormal(matRot);
		Dir.Normalize();

		// 타깃 세팅: 존재할 때만 설정 (nullptr이어도 총알은 계속 생성)
		if (TargetGoblin) 
			TargetGoblin->SetGoblinKnockBackTarget(Bullet);

		if (TargetElf)    
			TargetElf->SetElifKnockBackTarget(Bullet);
	}
}
void CPlayerObject::Skill8FireUpdate(float DeltaTime)
{

}
#pragma endregion 스킬 7번 중력탄(몬스터 끌어들이기)







