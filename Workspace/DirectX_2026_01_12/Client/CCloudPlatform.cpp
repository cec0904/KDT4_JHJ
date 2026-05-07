#include "pch.h"

#include "CCupHead.h"

#include "CCloudPlatform.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

Client::CCloudPlatform::CCloudPlatform()
	:CSceneObject()
{

}

Client::CCloudPlatform::CCloudPlatform(const CCloudPlatform& Prototype)
	:CSceneObject(Prototype)
{

}

Client::CCloudPlatform::CCloudPlatform(CCloudPlatform&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

Client::CCloudPlatform::~CCloudPlatform()
{

}

BOOL Client::CCloudPlatform::Init()
{
	CSceneObject::Init();

	// 1. Root 컴포넌트 생성 (피봇)
	mRoot = CreateComponent<Engine::CSceneComponent>();
	SetRootComponent(mRoot);
	// 1-1. Root는 피봇 용이므로, 기본 0,0,0 설정
	mRoot->SetRelativePos(0.0f, 0.0f, 0.0f);

	// 2. SpreiteCompoent 생선
	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mRoot->AddChild(mSprite);

	mSprite->SetTexture("Tex_GreenBox", TEXT("Texture\\DebugImage\\GreenBox.png"));
	mSprite->SetZOrder(Engine::DragonZorder::Clound);
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetRelativePos(0.0f, 0.0f);

	// 절대 크기로 설정 월드 상의 크기
	mSprite->SetWorldScale(250.0f, 75.0f, 1.0f);

	// 애니메이션 설정
	mAnimation = mSprite->CreateAnimation2D<Engine::CAnimation2D>();
	mAnimation->AddSequence("dragon1_cloud_idle", 1.0f, 1.0f, true, false);
	mAnimation->AddSequence("dragon1_cloud_down", 1.0f, 1.0f, true, false);
	mAnimation->ChangeAnimation("dragon1_cloud_idle");

	// 픽셀용 이미지 빨간색 이미지
	mSpritePixel = CreateComponent<Engine::CSpriteComponent>();
	mRoot->AddChild(mSpritePixel);

	mSpritePixel->SetTexture("Tex_RedBox", TEXT("Texture\\DebugImage\\RedBox.png"));
	mSpritePixel->SetZOrder(Engine::DragonZorder::BACKGROUND_FIXEL);
	mSpritePixel->SetPivot(0.5f, 0.5f);
	mSpritePixel->SetRelativePos(0.0f, 0.0f);

	mSpritePixel->SetWorldScale(130.0f, 10.0f, 0.0f);

	

	// 3. 픽셀 콜라이더
	mPixelCollider = CreateComponent<Engine::CColliderPixel>();
	mRoot->AddChild(mPixelCollider);

	mPixelCollider->ClearCollisionColors();

	mPixelCollider->SetPixelMap("Tex_RedBox");
	mPixelCollider->SetCollisionProfile("CloudPlatform");

	// 빨간색 픽셀만 충돌 가능
	mPixelCollider->AddCollisionColor({ 255, 0, 0, 255 });

	// 텍스처의 원본 크기를 사용하는 것이 아닌, 월드 스케일을 기준으로 픽셀 경계를 체크한다.
	mPixelCollider->SetUseWorldScaleBoundary(true);

	// 픽셀 콜라이더의 크기를, 스프라이트의 크기와 동일하게 맞춰준다.
	mPixelCollider->SetWorldScale(130.0f, 10.0f, 0.0f);

	mPixelCollider->SetCollisionBeginFunc<CCloudPlatform>(this, &CCloudPlatform::OnCollisionBegin);
	mPixelCollider->SetCollisionOverlapFunc<CCloudPlatform>(this, &CCloudPlatform::OnCollisionOverlap);
	mPixelCollider->SetCollisionEndFunc<CCloudPlatform>(this, &CCloudPlatform::OnCollisionEnd);

	CCloudPlatform::StateManagerBeginPlay();

	mVelocity = { CCupHeadGameDataBase::DataAcess.CLOUD_MOVE_SPEED, 0.0f, 0.0f };

	mIsMoving = true;


	return TRUE;
}

BOOL Client::CCloudPlatform::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT Client::CCloudPlatform::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	// 디버그 모드에 따라 픽셀 스프라이트 표시 여부 조정
	if (mDebug == true)
	{
		// 디버그 활성화: 픽셀 스프라이트를 구름 위에 표시
		mSpritePixel->SetZOrder(Engine::DragonZorder::Clound + 1);
	}
	else if (mDebug == false)
	{
		// 디버그 비활성화: 픽셀 스프라이트를 배경으로 숨김
		mSpritePixel->SetZOrder(Engine::DragonZorder::BACKGROUND_FIXEL);
	}

	// 투명도 조정
	mSpritePixel->SetOpacity(mOpacity);

	return S_OK;
}

HRESULT Client::CCloudPlatform::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mIsMoving)
	{
		AddRelativePos(mVelocity * DeltaTime);
	}

	// 화면 왼쪽 밖으로 완전히 나가면 제거
	if (GetWorldPosition().x < -800.0f)
	{
		Destroy();
	}

	return S_OK;
}

CCloudPlatform* Client::CCloudPlatform::Clone()
{
	return new CCloudPlatform(*this);
}

HRESULT Client::CCloudPlatform::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

float CCloudPlatform::GetOpacity() const
{
	return mOpacity;
}

void CCloudPlatform::OnCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (Dest->GetProfile()->mChannel == ECollisionChannel::Sensor)
	{
		auto owner = Dest->GetOwner();

		if (owner)
		{
			Client::CCupHead* player = dynamic_cast<Client::CCupHead*>(owner);
			if (player)
			{
				// 플레이어에게 현재 플랫폼을 자신으로 설정
				player->SetCurrentPlatform(this);
			}
		}
	}
}

void CCloudPlatform::OnCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest)
{
	if (mStateManager) { mStateManager->ChangeState("React"); }
}

void CCloudPlatform::OnCollisionEnd(Engine::CColliderBase* Dest)
{
	if (mStateManager) { mStateManager->ChangeState("Idle"); }

	if (Dest->GetProfile()->mChannel == ECollisionChannel::Sensor)
	{
		auto owner = Dest->GetOwner();
		if (owner)
		{
			Client::CCupHead* player = dynamic_cast<Client::CCupHead*>(owner);
			if (player && player->GetCurrentPlatform() == this)
			{
				player->SetCurrentPlatform(nullptr);
			}
		}
	}
}

void CCloudPlatform::StateManagerBeginPlay()
{
	mStateManager = std::make_unique<Engine::CStateManager>();

	// 1. Idle 상태: 평상시 (가만히 있는 구름)
	mStateManager->CreateState("Idle")
		->SetEnter([this]()
			{
				if (mAnimation)
				{
					mAnimation->ChangeAnimation("dragon1_cloud_idle");
				}
				// mSprite(이미지)만 원래 위치로 복구함.
				if (mSprite)
				{
					mSprite->SetRelativePos(0.0f, 0.0f, 0.0f);
				}
			});

	// 2. React 상태: 충돌 시
	mStateManager->CreateState("React")
		->SetEnter([this]()
			{
				if (mAnimation)
				{
					mAnimation->ChangeAnimation("dragon1_cloud_down");
				}

				// mSprite(이미지)만 아래로 내림
				if (mSprite)
				{
					mSprite->SetRelativePos(0.0f, 20.0f, 0.0f);
				}
			});

	// 초기 상태 설정
	mStateManager->ChangeState("Idle");
}

void CCloudPlatform::SetOpacity(const FLOAT& _Opacity)
{
	if (mSprite)
	{
		mSpritePixel->SetOpacity(_Opacity);
	}
}

void CCloudPlatform::SetDebugPixel(const bool& Active)
{
	if (Active)
	{
		mSpritePixel->SetZOrder(Engine::DragonZorder::Debug);
	}
	else
	{
		mSpritePixel->SetZOrder(Engine::DragonZorder::BACKGROUND_FIXEL);
	}
}

