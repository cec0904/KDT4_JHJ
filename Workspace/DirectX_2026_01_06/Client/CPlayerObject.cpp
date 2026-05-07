#include "pch.h"

/// <summery>
/// For Engine
/// </summery>
#include <Engine/CCameraManager.h>
#include <Engine/CScene.h>
#include <Engine/CInput.h>
#include <Engine/CShader.h>

//#include <Engine/CColliderAABB2D.h>
//#include <Engine/CColliderSphere2D.h>
#include <Engine/CColliderOBB2D.h>
#include <Engine/CColliderLine2D.h>
#include <Engine/CColliderBase.h>

#include <Engine/CAnimation2DData.h>
#include <Engine/CTexture.h>

#include <Engine/CProfileManager.h>


/// <summery>
/// For Client
/// </summery>
#include "CPlayerObject.h"
#include "Client_Enum.h"

/// <summery>
/// For Object
/// </summery>
#include "CBulletObject.h"
#include "CTornadoBullet.h"
#include "CTalonBullet.h"
#include "CGravityBullet.h"
#include "CKnockbackBullet.h"

#include "CTeacherGravityBullet.h"

#include "CSustainedDamageBullet.h"
#include "CPenetratingBullet.h"

/// <summery>
/// For Monster
/// </summery>
#include "CMonsterObject.h"
#include "CGunnerMonster.h"
#include "CNearingMonster.h"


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
	//mRoot = CreateComponent<Engine::CStaticMeshComponent>();
	mRoot = CreateComponent<Engine::CSpriteComponent>();
	//mBody = CreateComponent<Engine::CColliderAABB2D>();
	//mBody = CreateComponent<Engine::CColliderSphere2D>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();
	//mLine = CreateComponent<Engine::CColliderLine2D>();

	mMovement = CreateComponent<Engine::CMovementComponent>();
	mRotation = CreateComponent<Engine::CRotationComponent>();

	//mRoot->SetMesh("CenterTexRect");
	mRoot->SetTexture("BonoBono", TEXT("Texture/BonoBono.png"), 0);
	//mRoot->AddTexture(0, "BonoBono", TEXT("Texture/Level/TitleLevel/Title_Background.png"), 0);
	mRoot->SetTint(1.0f, 1.0f, 1.0f);
	mRoot->SetPivot(0.5f, 0.5f);
	mRoot->SetOpacity(mOpacity);
	//mRoot->SetShader("ColorMeshShader");

	mRoot->SetWorldPos(0.f, 0.f, 0.0f);
	//mRoot->SetWorldScale(100.f, 100.f, 0.f);
	mRoot->SetWorldScale(100.f, 100.f, 1.f);
	SetRootComponent(mRoot);

	mAnimation = mRoot->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("PlayerIdle", 1.f, 1.f, true, false);
	mAnimation->AddSequence("PlayerWalk", 1.f, 1.f, true, false);
	mAnimation->AddSequence("PlayerAttack", 1.f, 0.6f, true, false);

	mAnimation->SetEndFunction("PlayerAttack", this, &CPlayerObject::AttackEnd);
	mAnimation->AddNotify("PlayerAttack", 1, this, &CPlayerObject::AttackNotify);

	mRoot->SetFlip(false);

	mRoot->AddChild(mBody);
	mBody->SetBoxSize(100.0f, 100.0f);
	mBody->SetCollisionProfile("Player");
	//mBody->SetRadius(50.0f);

	//mBody->AddChild(mLine);
	//mLine->SetCollisionProfile("Player");
	//mLine->SetLineDistance(300.f);
	//mLine->SetRelativePos(0.f, 50.f);

	//mBody->SetCollisionBeginFunc<CPlayerObject>(this, &CPlayerObject::CollisionPlayer);
	//mBody->SetCollisionEndFunc<CPlayerObject>(this, &CPlayerObject::CollisionPlayerEnd);
	mBody->SetCollisionOverlapFunc<CPlayerObject>(this, &CPlayerObject::CollisionPlayer);
	//mRoot->AddChild(mCamera);
	//mCamera->SetRelativePos(0.f, 0.f, -5.5f);

	/*{
		// Directional sensor colliders
		const float fBodyWidth = 100.f;
		const float fBodyHeight = 100.f;
		const float fSensorThickness = 5.f;
		const float fSensorOffset = 2.f;

		m_TopSensor = CreateComponent<Engine::CColliderOBB2D>();
		m_TopSensor->SetBoxSize(fBodyWidth, fSensorThickness);
		m_TopSensor->SetRelativePos(0.f, (fBodyHeight / 2.f) + fSensorOffset);
		m_TopSensor->SetCollisionProfile("Player");
		m_TopSensor->SetCollisionOverlapFunc<CPlayerObject>(this, &CPlayerObject::OnTopSensorCollision);
		m_TopSensor->SetCollisionEndFunc<CPlayerObject>(this, &CPlayerObject::OnTopSensorCollisionEnd);
		mBody->AddChild(m_TopSensor);

		m_BottomSensor = CreateComponent<Engine::CColliderOBB2D>();
		m_BottomSensor->SetBoxSize(fBodyWidth, fSensorThickness);
		m_BottomSensor->SetRelativePos(0.f, -(fBodyHeight / 2.f) - fSensorOffset);
		m_BottomSensor->SetCollisionProfile("Player");
		m_BottomSensor->SetCollisionOverlapFunc<CPlayerObject>(this, &CPlayerObject::OnBottomSensorCollision);
		m_BottomSensor->SetCollisionEndFunc<CPlayerObject>(this, &CPlayerObject::OnBottomSensorCollisionEnd);
		mBody->AddChild(m_BottomSensor);

		m_LeftSensor = CreateComponent<Engine::CColliderOBB2D>();
		m_LeftSensor->SetBoxSize(fSensorThickness, fBodyHeight);
		m_LeftSensor->SetRelativePos(-(fBodyWidth / 2.f) - fSensorOffset, 0.f);
		m_LeftSensor->SetCollisionProfile("Player");
		m_LeftSensor->SetCollisionOverlapFunc<CPlayerObject>(this, &CPlayerObject::OnLeftSensorCollision);
		m_LeftSensor->SetCollisionEndFunc<CPlayerObject>(this, &CPlayerObject::OnLeftSensorCollisionEnd);
		mBody->AddChild(m_LeftSensor);

		m_RightSensor = CreateComponent<Engine::CColliderOBB2D>();
		m_RightSensor->SetBoxSize(fSensorThickness, fBodyHeight);
		m_RightSensor->SetRelativePos((fBodyWidth / 2.f) + fSensorOffset, 0.f);
		m_RightSensor->SetCollisionProfile("Player");
		m_RightSensor->SetCollisionOverlapFunc<CPlayerObject>(this, &CPlayerObject::OnRightSensorCollision);
		m_RightSensor->SetCollisionEndFunc<CPlayerObject>(this, &CPlayerObject::OnRightSensorCollisionEnd);
		mBody->AddChild(m_RightSensor);
	}*/
	


	mMovement->SetUpdateComponent(mRoot);
	mMovement->SetMoveSpeed(500.f);

	mRotation->SetUpdateComponent(mRoot);


	//m_Scene->GetCameraManager()->SetViewTarget(mCamera);
	// 카메라
	mCamera = CreateComponent<Engine::CCameraComponent>();
	mCamera->SetProjectionType(eCameraProjectionType::Orthographic);
	mRoot->AddChild(mCamera);

	//m_Scene->GetCameraManager()->SetViewTarget(mCamera);

	// 위성 만들기
	mRotationPivot = CreateComponent<Engine::CSceneComponent>();

	//mSub = CreateComponent<Engine::CStaticMeshComponent>();
	mSub = CreateComponent<Engine::CSpriteComponent>();

	mRoot->AddChild(mRotationPivot);
	mRotationPivot->AddChild(mSub);

	// 위성 1 만들기
	mSub->SetTexture("BonoBono");
	mSub->SetTint(1.f, 1.f, 1.f);
	mSub->SetPivot(0.5f, 0.5f);
	mSub->SetOpacity(mOpacity);
	//mSub->SetShader("ColorMeshShader");
	mSub->SetRelativePos(-200.0f, 0.0f, 0.0f);
	mSub->SetRelativeScale(0.5f, 0.5f, 1.0f);


	// 위성 2 만들기
	//mSub2 = CreateComponent<Engine::CStaticMeshComponent>();
	mSub2 = CreateComponent<Engine::CSpriteComponent>();
	mRotationPivot->AddChild(mSub2);

	mSub2->SetTexture("BonoBono");
	//mSub2->SetShader("ColorMeshShader");
	mSub2->SetTint(1.f, 1.f, 1.f);
	mSub2->SetPivot(0.5f, 0.5f);
	mSub2->SetOpacity(mOpacity);
	mSub2->SetRelativePos(+200.0f, 0.0f, 0.0f);
	mSub2->SetRelativeScale(0.5f, 0.5f, 1.0f);

	//입력
	m_Scene->GetInput()->AddBindKey("MoveUp", 'W');
	m_Scene->GetInput()->AddBindKey("MoveDown", 'S');

	m_Scene->GetInput()->AddBindFunction("MoveUp", EInputType::HOLD, this, &CPlayerObject::MoveUp);
	m_Scene->GetInput()->AddBindFunction("MoveDown", EInputType::HOLD, this, &CPlayerObject::MoveDown);

	m_Scene->GetInput()->AddBindKey("MoveLeft", 'A');
	m_Scene->GetInput()->AddBindKey("MoveRight", 'D');

	m_Scene->GetInput()->AddBindFunction("MoveLeft", EInputType::HOLD, this, &CPlayerObject::MoveLeft);
	m_Scene->GetInput()->AddBindFunction("MoveRight", EInputType::HOLD, this, &CPlayerObject::MoveRight);

	//회전
	m_Scene->GetInput()->AddBindKey("RotationZ", 'E');
	m_Scene->GetInput()->AddBindKey("RotationZInv", 'Q');

	m_Scene->GetInput()->AddBindFunction("RotationZ", EInputType::HOLD, this, &CPlayerObject::RoationZ);
	m_Scene->GetInput()->AddBindFunction("RotationZInv", EInputType::HOLD, this, &CPlayerObject::RoationZInv);

	// 발사
	m_Scene->GetInput()->AddBindKey("Fire", VK_SPACE);

	m_Scene->GetInput()->AddBindFunction("Fire", EInputType::DOWN, this, &CPlayerObject::Fire);

	// 스킬
	// 같이 입력할 때
	m_Scene->GetInput()->AddBindKey("Skill1", VK_NUMPAD1);
	m_Scene->GetInput()->ChangeKeyCtrl("Skill1", true);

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

	m_Scene->GetInput()->AddBindKey("Skill6", VK_NUMPAD6);
	m_Scene->GetInput()->AddBindFunction("Skill6", EInputType::DOWN, this, &CPlayerObject::Skill6);

	m_Scene->GetInput()->AddBindKey("Skill7", VK_NUMPAD7);
	m_Scene->GetInput()->AddBindFunction("Skill7", EInputType::DOWN, this, &CPlayerObject::Skill7);

	m_Scene->GetInput()->AddBindKey("Skill8", VK_NUMPAD8);
	m_Scene->GetInput()->AddBindFunction("Skill8", EInputType::DOWN, this, &CPlayerObject::Skill8);

	m_Scene->GetInput()->AddBindKey("Skill9", VK_NUMPAD9);
	m_Scene->GetInput()->AddBindFunction("Skill9", EInputType::DOWN, this, &CPlayerObject::Skill9);

	m_Scene->GetInput()->AddBindKey("Skill9", VK_NUMPAD9);
	m_Scene->GetInput()->AddBindFunction("Skill9", EInputType::DOWN, this, &CPlayerObject::Skill9);

	m_Scene->GetInput()->AddBindKey("Skill10", 'R');
	m_Scene->GetInput()->AddBindFunction("Skill10", EInputType::DOWN, this, &CPlayerObject::Skill10);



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


HRESULT CPlayerObject::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	// 이동 로직이 실행되기 전에 현재 위치를 저장합니다.
	m_PrevPos = GetWorldPosition();

	return S_OK;
}



HRESULT CPlayerObject::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	mRoot->SetOpacity(mOpacity);
	mSub->SetOpacity(mOpacity);
	mSub2->SetOpacity(mOpacity);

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

	if (mMovement->GetVelocityLength() == 0.f && mAutoBasePose == true)
	{
		mAnimation->ChangeAnimation("PlayerIdle");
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


	return S_OK;
}

HRESULT CPlayerObject::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);


	return S_OK;
}


void CPlayerObject::Damage(float Damage)
{
	mHP -= Damage;
}

void CPlayerObject::MoveUp(float DeltaTime)
{
	//Engine::FVector3D Pos = mRootComponent->GetWorldPosition();
	////Engine::FVector3D Dir = { 0.f, 1.f, 0.f };

	//Engine::FVector3D Dir = mRootComponent->GetAxis(EAxis::Y);

	//mRootComponent->SetWorldPos(Pos + Dir * DeltaTime * 3.0f);
	if (m_bIsBlockedUp)
	{

		return;
	}

	mAnimation->ChangeAnimation("PlayerWalk");
	mRoot->SetFlip(false);

	mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y));

}

void CPlayerObject::MoveDown(float DeltaTime)
{
	//Engine::FVector3D Pos = mRootComponent->GetWorldPosition();
	////Engine::FVector3D Dir = { 0.0f, -1.0f, 0.0f };

	//Engine::FVector3D Dir = mRootComponent->GetAxis(EAxis::Y);

	//mRootComponent->SetWorldPos(Pos + Dir * DeltaTime * -3.0f);
	if (m_bIsBlockedDown)
	{

		return;
	}

	mAnimation->ChangeAnimation("PlayerWalk");
	mRoot->SetFlip(true);

	mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y) * -1.0f);
	//mMovement->AddMove(mRootComponent->GetAxis(EAxis::Y) * Engine::FVector3D{ 0.0f, -1.0f, 0.0f });

}

void CPlayerObject::MoveRight(float DeltaTime)
{
	if (m_bIsBlockedRight)
	{

		return;
	}
	mMovement->AddMove(mRootComponent->GetAxis(EAxis::X));
}

void CPlayerObject::MoveLeft(float DeltaTime)
{
	if (m_bIsBlockedLeft)
	{

		return;
	}
	mMovement->AddMove(mRootComponent->GetAxis(EAxis::X) * -1.0f);

}

void CPlayerObject::RoationZ(float DeltaTime)
{
	/*Engine::FVector3D Rot = mRootComponent->GetWorldRotation();
	mRootComponent->SetWorldRotationZ(Rot.z + -90.f * DeltaTime);*/

	mAnimation->ChangeAnimation("PlayerWalk");
	mRoot->SetFlip(false);
	mMovement->AddMove(mRootComponent->GetAxis(EAxis::X));
}

void CPlayerObject::RoationZInv(float DeltaTime)
{
	/*Engine::FVector3D Rot = mRootComponent->GetWorldRotation();
	mRootComponent->SetWorldRotationZ(Rot.z + 90.f * DeltaTime);*/

	//mRotation->AddMoveZ(90.f);

	mAnimation->ChangeAnimation("PlayerWalk");
	mRoot->SetFlip(true);
	mMovement->AddMove(mRootComponent->GetAxis(EAxis::X) * -1);
}

#pragma region 기본 발사
void CPlayerObject::Fire(float DeltaTime)
{
	mAnimation->ChangeAnimation("PlayerAttack");
	mAutoBasePose = false;

	static INT nCount = 0;

	nCount = (nCount + 1);

	// 1. 관통 총알 싹싹
	if (nCount >= 3)
	{

		// 여기서 총알을 만들 것이고,
		CPenetratingBullet* Bullet = m_Scene->CreateObj<CPenetratingBullet>("CPenetratingBullet");
		CSceneComponent* Root = Bullet->GetRootComponent();

		// 총알의 시작 위치 == 나의 월드 위치!
		Root->SetWorldPos(mRootComponent->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Root->SetWorldScale(50.0f, 50.0f, 1.0f);
		Bullet->SetLifeTime(2.0f);

		nCount = 0;
	}
	// 2. 일반총알 싹싹
	else if (nCount < 3)
	{
		// 여기서 총알을 만들 것이고,
		CBulletObject* Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
		Bullet->SetBulletCollisionProfile("PlayerAttack");

		CSceneComponent* Root = Bullet->GetRootComponent();

		// 총알의 시작 위치 == 나의 월드 위치!
		Root->SetWorldPos(mRootComponent->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Root->SetWorldScale(50.0f, 50.0f, 1.0f);
		Bullet->SetLifeTime(10.0f);
	}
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

	if (nullptr != mSkill1Object->GetBody())
	{
		mSkill1Object->GetBody()->SetBoxSize(Scale.x, Scale.y);
	}

	mSkill1Object->GetRootComponent()->SetWorldScale(Scale);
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
		Bullet->SetLifeTime(2.0f);
		Bullet->SetBulletSpeed(150.0f);
		Bullet->SetWorldScale(50.0f, 50.0f);

		Bullet = m_Scene->CreateObj<CBulletObject>("Bullet");
		Root = Bullet->GetRootComponent();
		//총알의 시작 위치 == 내 월드 위치
		Root->SetWorldPos(mSub2->GetWorldPosition());
		Root->SetWorldRotation(mRootComponent->GetWorldRotation());
		Bullet->SetLifeTime(2.0f);
		Bullet->SetBulletSpeed(150.0f);
		Bullet->SetWorldScale(50.0f, 50.0f);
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
			// 확장
		case eBLADESTATUS::BS_EXTEND:
		{
			mSkill5Dists[x] += mSkill5ExpandSpeed * DeltaTime;
			if (mSkill5Dists[x] >= mSkill5MaxDist)
			{
				mSkill5Dists[x] = mSkill5MaxDist;
				mSkill5States[x] = eBLADESTATUS::BS_MAINTAIN;
				mSkill5HoldAcc[x] = 0.0f;
			}
			break;
		}
		// 유지
		case eBLADESTATUS::BS_MAINTAIN:
		{
			mSkill5HoldAcc[x] += DeltaTime;
			if (mSkill5HoldAcc[x] >= mSkill5HoldTime)
			{
				mSkill5States[x] = eBLADESTATUS::BS_RETURN;
			}
			break;
		}
		case eBLADESTATUS::BS_RETURN: // 복귀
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
}
#pragma endregion 스킬 6번 [강사님이 만드신 닌자(?)]]

//#pragma region 스킬 7번 중력탄(몬스터 끌어들이기)
//void CPlayerObject::Skill7(float DeltaTime)
//{
//	FVector3D Dir = mRoot->GetAxis(EAxis::Y);
//	FVector3D Rot = mRoot->GetWorldRotation();
//
//	FMatrix matRot;
//	matRot.RotationZ(45.f);
//
//	// 1-1. 다운 캐스팅을 하여,
//	// CSceneObject -> CMonsterObject -> CGoblinMonsterObject, CElfMonsterObject
//	// CGoblinMonsterObject, CElfMonsterObject를 가져옴.
//	CNearingMonster* TargetNearing = dynamic_cast<CNearingMonster*>(m_Scene->FindObjectByName("NearingMonster"));
//	CGunnerMonster* TargetGunner = dynamic_cast<CGunnerMonster*>(m_Scene->FindObjectByName("GunnerMonster"));
//
//	for (size_t i = 0; i < 1; ++i)
//	{
//		CGravityBullet* Bullet = m_Scene->CreateObj<CGravityBullet>("GravityBullet");
//
//		CSceneComponent* Root = Bullet->GetRootComponent();
//		FVector3D Pos = mRoot->GetWorldPosition();
//		Root->SetWorldPos(Pos + Dir);
//		Root->SetWorldRotation(Rot);
//		Root->SetWorldScale(50.f, 50.f, 1.f);
//
//		// 1-2. 다음 방향으로 회전
//		Rot.z += 45.f;
//		Dir = Dir.TransformNormal(matRot);
//		Dir.Normalize();
//
//		// 2-1. 고블린 -> 총알의 타겟을 알아야한다.
//		// 그래야 몬스터가 불렛 쪽으로 가니까.
//		if (TargetNearing)
//		{
//			// 고블린의 타겟 설정을 CGravity Bullet
//			TargetNearing->SetGrvitiyTarget(Bullet);
//		}
//
//		// 2-1. 엘프 -> 총알의 타겟을 알아야한다.
//		// 그래야 몬스터가 불렛 쪽으로 가니까.
//		if (TargetGunner)
//		{
//			// 엘프의 타겟 설정을 CGravity Bullet
//			TargetGunner->SetGrvitiyTarget(Bullet);
//		}
//	}
//}
//
//void CPlayerObject::Skill7FireUpdate(float DeltaTime)
//{
//
//}
//#pragma endregion 스킬 7번 중력탄(몬스터 끌어들이기)

//#pragma region 스킬 8번 몬스터 밀기
//
//void CPlayerObject::Skill8(float DeltaTime)
//{
//	FVector3D Dir = mRoot->GetAxis(EAxis::Y);
//	FVector3D Rot = mRoot->GetWorldRotation();
//
//	FMatrix matRot;
//	matRot.RotationZ(45.f);
//
//	// 1-1. 다운 캐스팅을 하여,
//	// CSceneObject -> CMonsterObject -> CGoblinMonsterObject, CElfMonsterObject
//	// CGoblinMonsterObject, CElfMonsterObject를 가져옴.
//	CNearingMonster* TargetNearing = dynamic_cast<CNearingMonster*>(m_Scene->FindObjectByName("NearingMonster"));
//	CGunnerMonster* TargetGunner = dynamic_cast<CGunnerMonster*>(m_Scene->FindObjectByName("GunnerMonster"));
//
//	// 1-2. 총알 생성
//	CKnockbackBullet* Bullet = m_Scene->CreateObj<CKnockbackBullet>("KnockBackBullet");
//
//	CSceneComponent* Root = Bullet->GetRootComponent();
//	FVector3D Pos = mRoot->GetWorldPosition();
//	Root->SetWorldPos(Pos + Dir);
//	Root->SetWorldRotation(Rot);
//	Root->SetWorldScale(50.f, 50.f, 1.f);
//
//	// 2-1. 총알에 고블린 추가 
//	if (nullptr != TargetNearing)
//	{
//		// 2-1-1. 타겟 설정
//		// 불렛은 고블린을 타겟으로 잡아야 한다. 그래야 밀 수 있음.
//		Bullet->AddTarget(TargetNearing);
//	}
//
//	// 2-2. 총알에 엘프 추가
//	if (nullptr != TargetGunner)
//	{
//		// 2-1-2. 타겟 설정
//		// 불렛은 엘프를 타겟으로 잡아야한다. 그래야 밀 수 있다.
//		Bullet->AddTarget(TargetGunner);
//	}
//
//}
//
//void CPlayerObject::Skill8FireUpdate(float DeltaTime)
//{
//
//
//}
//
//#pragma endregion 스킬 8번 몬스터 밀기

#pragma region 스킬 7번 선생님 스킬(중력탄 Pull)
void CPlayerObject::Skill7(float DeltaTime)
{
	CTeacherGravityBullet* Bullet = m_Scene->CreateObj<CTeacherGravityBullet>("PullBullet");

	FVector3D Pos = GetWorldPosition();
	FVector3D Dir = GetAxis(EAxis::Y);
	Bullet->SetWorldPos(Pos + Dir * 75.f);
	Bullet->SetWorldRotation(GetWorldRotation());
}
#pragma endregion

#pragma region 스킬 8번 선생님 스킬(중력탄 Push)
void CPlayerObject::Skill8(float DeltaTime)
{
	CTeacherGravityBullet* Bullet = m_Scene->CreateObj<CTeacherGravityBullet>("PushBullet");

	FVector3D Pos = GetWorldPosition();
	FVector3D Dir = GetAxis(EAxis::Y);
	Bullet->SetWorldPos(Pos + Dir * 75.f);
	Bullet->SetWorldRotation(GetWorldRotation());
	Bullet->SetGravityType(EGravityType::PUSH);
}
#pragma endregion

#pragma region 스킬 9번 지속 데미지 총알
void CPlayerObject::Skill9(float DeltaTime)
{
	CSustainedDamageBullet* Bullet = m_Scene->CreateObj<CSustainedDamageBullet>("SustaunedDamageBullet");

	FVector3D Pos = GetWorldPosition();
	FVector3D Dir = GetAxis(EAxis::Y);
	Bullet->SetWorldPos(Pos + Dir * 75.f);
	Bullet->SetWorldRotation(GetWorldRotation());
}
#pragma endregion

#pragma region 스킬 10번 관통 총알
void CPlayerObject::Skill10(float DeltaTime)
{
	// 여기서 총알을 만들 것이고,
	CPenetratingBullet* Bullet = m_Scene->CreateObj<CPenetratingBullet>("Bullet");
	CSceneComponent* Root = Bullet->GetRootComponent();

	// 총알의 시작 위치 == 나의 월드 위치!
	Root->SetWorldPos(mRootComponent->GetWorldPosition());
	Root->SetWorldRotation(mRootComponent->GetWorldRotation());
	Root->SetWorldScale(50.0f, 50.0f, 1.0f);
}
#pragma endregion



#pragma region 플레이어 충돌
void CPlayerObject::CollisionPlayer(const FVector3D& HitPoint, CColliderBase* Dest)
{
	// 이 함수는 이제 다른 오브젝트(예: 적, 아이템)와의 충돌에만 사용될 수 있습니다.
	// 벽과의 충돌은 센서 콜라이더가 처리합니다.
	// 만약 mBody가 벽과 충돌했을 때의 로직이 여전히 필요하다면 여기에 유지할 수 있지만,
	// 위치를 되돌리는 로직은 주석 처리하거나 삭제하는 것이 좋습니다.

	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		SetWorldPos(m_PrevPos);
	}
}

void CPlayerObject::CollisionPlayerEnd(CColliderBase* Dest)
{

}

void CPlayerObject::OnTopSensorCollision(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedUp = TRUE;
	}
}

void CPlayerObject::OnTopSensorCollisionEnd(CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedUp = FALSE;
	}
}

void CPlayerObject::OnBottomSensorCollision(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedDown = TRUE;
	}
}

void CPlayerObject::OnBottomSensorCollisionEnd(CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedDown = FALSE;
	}
}

void CPlayerObject::OnLeftSensorCollision(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedLeft = TRUE;
	}
}

void CPlayerObject::OnLeftSensorCollisionEnd(CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedLeft = FALSE;
	}
}

void CPlayerObject::OnRightSensorCollision(const FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedRight = TRUE;
	}
}

void CPlayerObject::OnRightSensorCollisionEnd(CColliderBase* Dest)
{
	if (Dest->GetProfile()->mName == "PixelCollision")
	{
		m_bIsBlockedRight = FALSE;
	}
}
#pragma endregion 플레이어 충돌

#pragma region 플레이어 어택
void CPlayerObject::AttackEnd()
{
	mAutoBasePose = true;
}
void CPlayerObject::AttackNotify()
{

}
#pragma endregion
