#include "pch.h"
#include <Engine/CScene.h>
// 이펙트 헤더 추가
#include "CMeteoDustEffect.h" 
#include "CMeteo.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CMeteo::CMeteo()
	:CSceneObject()
{

}

Client::CMeteo::CMeteo(const CMeteo& Prototype)
	:CSceneObject(Prototype)
{

}

Client::CMeteo::CMeteo(CMeteo&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

Client::CMeteo::~CMeteo()
{
	CMeteo::Free();
}

BOOL Client::CMeteo::Init()
{
	CSceneObject::Init();

	//ASSET_MGR->GetSoundManager()->Play("dragon_meteor_a_loop");

	mSprtie = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderSphere2D>();

	

	mSprtie->SetOpacity(mOpacity);
	mSprtie->SetTint(1.0f, 1.0f, 1.0f);
	mSprtie->SetPivot({ 0.5f, 0.5f });
	mSprtie->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mSprtie->SetName("Meteo");
	mSprtie->SetZOrder(Engine::DragonZorder::Meteo);

	SetRootComponent(mSprtie);

	mSprtie->AddChild(mBody);

	mAnimation = mSprtie->CreateAnimation2D<Engine::CAnimation2D>();
	mAnimation->AddSequence("Meteor", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("Meteor");

	mSprtie->SetAutoSize();

	mBody->SetZOrder(Engine::Z_Order::Collider);
	mBody->SetRadius(50.0f);

	mBody->SetCollisionProfile("MeteoProjectile");
	mDustTimer.TimerInit(0.1f);

	return TRUE;
}

BOOL Client::CMeteo::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT Client::CMeteo::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CMeteo::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	
	CMeteo::MoveCalculation(DeltaTime);

	return S_OK;
}

HRESULT Client::CMeteo::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT Client::CMeteo::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT Client::CMeteo::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT Client::CMeteo::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT Client::CMeteo::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CMeteo* Client::CMeteo::Clone()
{
	return new CMeteo(*this);
}



HRESULT CMeteo::SceneDebugRender(FLOAT DeltaTime)
{
	
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CMeteo::MoveCalculation(FLOAT DeltaTime)
{
	if (!mIsActive)
	{
		return;
	}

	// 1. 초기화
	if (mMoveTime == 0.0f)
	{
		mInitX = GetWorldPosition().x;
	}
	mMoveTime += DeltaTime;

	// ---------------------------------------------------------
	// 2. 위치 기반 곡선 계산
	// ---------------------------------------------------------
	float Height = mWaveAmplitude;
	float WidthCoeff = mWaveFrequency * XM_PI / 1280.0f;

	float MinSpeed = 300.0f;
	float MaxSpeed = mMoveSpeed;

	Engine::FVector3D currentPos = GetWorldPosition();
	float distTravelled = mInitX - currentPos.x;

	// 기울기 계산
	float derivative = Height * WidthCoeff * std::cosf(WidthCoeff * distTravelled);

	// ---------------------------------------------------------
	// 3. 이동 방향 벡터 생성
	// ---------------------------------------------------------
	Engine::FVector3D dir(-1.0f, -derivative, 0.0f);
	dir.Normalize();

	// ---------------------------------------------------------
	// 4. 깊이감(속도 변환) 적용
	// ---------------------------------------------------------
	float absY = std::abs(currentPos.y);
	float speedFactor = (360.0f - absY) / 360.0f;
	if (speedFactor < 0.2f) speedFactor = 0.2f;

	float currentSpeed = MinSpeed + (MaxSpeed - MinSpeed) * speedFactor;
	Engine::FVector3D velocity = dir * currentSpeed;

	// ---------------------------------------------------------
	// 5. 이동 및 회전 적용
	// ---------------------------------------------------------
	AddWorldPos(velocity * DeltaTime);

	// [수정] 회전 적용 (진행 방향 바라보기)
	float angleRad = std::atan2f(velocity.y, velocity.x);

	// ✅ 중요: 라디안 -> 각도(Degree) 변환 공식 수정 (180 / PI)
	float angleDeg = angleRad * (180.0f / XM_PI);

	angleDeg += 180.0f;

	// 스프라이트 회전 설정 (Z축 회전)
	mSprtie->SetRelativeRotationZ(angleDeg);

	// mAnimation->SetAnimationRotation(); // 불필요하면 제거 가능

	// ---------------------------------------------------------
	// 6. 기타 처리
	// ---------------------------------------------------------
	mDustTimer.UpdateTime(DeltaTime);
	if (mDustTimer.IsReadyTime())
	{
		CreateDustEffect();
	}

	if (GetWorldPosition().x < -800.0f)
	{
		mIsActive = false;

		//ASSET_MGR->GetSoundManager()->Stop("dragon_meteor_a_loop");
		Destroy();
	}
}

void CMeteo::CreateDustEffect()
{
	// 이펙트 생성
	CMeteoDustEffect* dust = m_Scene->CreateObj<CMeteoDustEffect>("MeteoDust");

	// 위치 설정 (현재 메테오 위치)
	dust->SetWorldPos(GetWorldPosition());
	dust->SetZOrder(Engine::DragonZorder::BackEffect);

	// 애니메이션 설정 (리소스 이름 확인 필요)
	// 예: "Meteo_Dust_Anim"
	dust->SetAnimation("MeteorSmoke", 0.5f, 1.0f, false, false);
}

void CMeteo::Free()
{
	CMeteo::SoundFree();
}

void CMeteo::SoundFree()
{
	//ASSET_MGR->GetSoundManager()->Stop("dragon_meteor_a_loop");
}