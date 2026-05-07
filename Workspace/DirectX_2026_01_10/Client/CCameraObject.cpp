#include "pch.h"

#include <Engine/CSceneComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CCameraComponent.h>
#include <Engine/CSpriteComponent.h>

#include <Engine/CDevice.h>

#include <Engine/CScene.h>
#include <Engine/CTexture.h>

#include <Engine/CAssetManager.h>
#include <Engine/CMaterial.h>
#include <Engine/CAnimation2DManager.h>
#include <Engine/CAnimation2DData.h>

#include "CSceneManager.h"

#include "CCameraObject.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CCameraObject::CCameraObject()
	: CSceneObject()
{

}

CCameraObject::CCameraObject(const CCameraObject& Prototype)
	: CSceneObject(Prototype)
{

}

CCameraObject::CCameraObject(CCameraObject&& Prototype) noexcept
	: CSceneObject(Prototype)
{

}

CCameraObject::~CCameraObject()
{

}

BOOL CCameraObject::Init()
{
	__super::Init();

	this->mRoot = CreateComponent<Engine::CSceneComponent>();

	this->mBackLayer = CreateComponent<Engine::CSpriteComponent>();
	this->mFrontLayer = CreateComponent<Engine::CSpriteComponent>();
	this->mFadeLayer = CreateComponent<Engine::CSpriteComponent>();
	this->mEndingFadeLayer = CreateComponent<Engine::CSpriteComponent>();

	this->mCamera = CreateComponent<Engine::CCameraComponent>();

	{
		this->mCamera->SetProjectionType(eCameraProjectionType::Orthographic);
		this->mCamera->SetWorldPos(0.0f, 0.0f);
	}

	{
		mPlayerHpViewLayer = CreateComponent<Engine::CSpriteComponent>();
		mPlayerHpViewLayer->SetEnable(true);
		mPlayerHpViewLayer->SetPivot({ 0.5f, 0.5f });
		mPlayerHpViewLayer->SetOpacity(1.0f);
		mPlayerHpViewLayer->SetTint({ 1.0f, 1.0f, 1.0f });

		mRoot->AddChild(mPlayerHpViewLayer);
	}

	{
		for (int i = 0; i < 5; ++i)
		{
			mParryCardLayers[i] = CreateComponent<Engine::CSpriteComponent>();
			mParryCardLayers[i]->SetEnable(false); // 초기에는 비활성화
			mParryCardLayers[i]->SetZOrder(702);
			// 위치는 Update에서 설정하거나 여기서 초기값 설정
			mRoot->AddChild(mParryCardLayers[i]);
		}
	}
	{
		for (size_t i = 0; i < 2; ++i)
		{
			mBulletType[i] = CreateComponent<Engine::CSpriteComponent>();
			mBulletType[i]->SetEnable(true);
			mBulletType[i]->SetZOrder(702);

			mRoot->AddChild(mBulletType[i]);
		}

		{
			mBulletType[ENUMCLASS(Client::Bullet_Type::Type::CPeashooter) - 1]->SetTexture("Tex_PeashooterUI",
				TEXT("Texture\\Level\\Player\\Ui\\PeashooterUI.png"));

			mBulletType[ENUMCLASS(Client::Bullet_Type::Type::Spread) - 1]->SetTexture("Tex_SpreadUI",
				TEXT("Texture\\Level\\Player\\Ui\\SpreadUI.png"));
		}
	}

	//FadeLayer
	{
		const auto& Resolution = CDevice::Get_Instance()->GetResolution();

		mFadeLayer->SetTexture("Tex_Back", TEXT("Texture\\DebugImage\\BlackBox.png"));
		mFadeLayer->SetWorldPos(0.0f, 0.0f);
		mFadeLayer->SetWorldScale((float)Resolution.Width, (float)Resolution.Height);
		mFadeLayer->SetPivot(0.5f, 0.5f);
		mFadeLayer->SetZOrder(Engine::Z_Order::FadeIn);
		mFadeLayer->SetEnable(false);

		mFadeAnimation = mFadeLayer->CreateAnimation2D<CAnimation2D>();

		mFadeAnimation->AddSequence("FADE_IN", 1.0f, 1.0f,  false, false);
		mFadeAnimation->AddSequence("FADE_OUT", 1.0f, 1.0f, false, false);

		mFadeAnimation->AddSequence("FADE_DELAY", 1.0f, 1.0f, true, false); // 루프(true)로 설정하여 계속 검은 화면 유지

		// 애니메이션 종료 콜백 등록
		mFadeAnimation->SetEndFunction("FADE_IN", this, &CCameraObject::OnFadeInEnd);
		mFadeAnimation->SetEndFunction("FADE_OUT", this, &CCameraObject::OnFadeOutEnd);
	}

	//EndingLayer
	{
		const auto& Resolution = CDevice::Get_Instance()->GetResolution();

		mEndingFadeLayer->SetTexture("Tex_Back", TEXT("Texture\\DebugImage\\BlackBox.png"));
		mEndingFadeLayer->SetWorldPos(0.0f, 0.0f);
		mEndingFadeLayer->SetWorldScale((float)Resolution.Width, (float)Resolution.Height);
		mEndingFadeLayer->SetPivot(0.5f, 0.5f);
		mEndingFadeLayer->SetZOrder(Engine::Z_Order::FadeIn);
		mEndingFadeLayer->SetEnable(false);

		mEndingAnimation = mEndingFadeLayer->CreateAnimation2D<CAnimation2D>();

		mEndingAnimation->AddSequence("FADE_OUT", 1.0f, 1.0f, false, false);

		mEndingAnimation->SetEndFunction("FADE_OUT", this, &CCameraObject::OnceFadeOutEnd);
	}

	this->SetRootComponent(this->mRoot);

	this->mRoot->AddChild(this->mBackLayer);

	this->mRoot->AddChild(this->mFrontLayer);

	// 페이드 레이어를 자식으로 추가
	this->mRoot->AddChild(this->mFadeLayer);

	this->mRoot->AddChild(this->mEndingFadeLayer);

	this->mRoot->AddChild(this->mCamera);

	{
		mAudio = CreateComponent<Engine::CAudioComponent>();
		mAudio->AddSound("LevelSelect", "WorldMap_LevelSelect_StartLevel");
	}

	return TRUE;
}

BOOL CCameraObject::Init(const char* FileName)
{
	__super::Init(FileName);


	return TRUE;
}

HRESULT CCameraObject::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	this->LayerUpdate(DeltaTime);
	this->CameraUpdate(DeltaTime);
	return S_OK;
}

HRESULT CCameraObject::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	// 페이드 상태가 아닐 때는 페이드 레이어를 비활성화하여 불필요한 렌더링 방지
	if (mFadeState == ECameraPade::Type::None)
	{
		mFadeLayer->SetEnable(false);
	}
	else
	{
		mFadeLayer->SetEnable(true);
	}

	if (mEndingFadeState == ECameraPade::Type::None)
	{
		mEndingFadeLayer->SetEnable(false);
	}
	else
	{
		mEndingFadeLayer->SetEnable(true);
	}

	return S_OK;

}

HRESULT CCameraObject::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);

	return S_OK;
}

HRESULT CCameraObject::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

// --- 페이드 제어 및 콜백 함수 구현 ---
void CCameraObject::StartFadeIn(std::function<void()> _callback)
{
	mOnFadeInEndCallback = _callback;
	mFadeLayer->SetEnable(true);
	mFadeLayer->SetOpacity(1.f); // 끊기는 느낌 방지를 위해 즉시 불투명하게
	mFadeState = ECameraPade::Type::FadeIn;
	mFadeAnimation->ChangeAnimation("FADE_IN");
}

void CCameraObject::StartFadeOut(std::function<void()> _callback)
{
	CCameraObject::PlayLevelStartSound();

	mOnFadeOutEndCallback = _callback;
	mFadeState = ECameraPade::Type::FadeOut;
	mFadeAnimation->ChangeAnimation("FADE_OUT");
}

void CCameraObject::StartOnceFadeOut()
{
	mEndingFadeState = ECameraPade::Type::FadeOutOnce;
	mEndingAnimation->ChangeAnimation("FADE_OUT");
}

void CCameraObject::OnFadeInEnd()
{
	mFadeState = ECameraPade::Type::None;
	if (mOnFadeInEndCallback)
	{
		mOnFadeInEndCallback();
	}
}

void CCameraObject::OnFadeOutEnd()
{
	CCameraObject::StopLevelStartSound();

	// 그 다음에 CallBack을 호출하여, 씬 전환을
	if (mOnFadeOutEndCallback)
	{
		mOnFadeOutEndCallback();
	}
}

void CCameraObject::OnceFadeInEnd()
{

}

void CCameraObject::OnceFadeOutEnd()
{
	::PostQuitMessage(0);
}

void CCameraObject::PlayLevelStartSound()
{
	const size_t SceneId = static_cast<size_t>(m_Scene->GetSceneType());
	if (SceneId != static_cast<size_t>(ELevelType::Type::TitleLevel))
	{
		if (mIsLevelStartSound == false)
		{

			mAudio->Play("LevelSelect");
			mIsLevelStartSound = true;
		}
	}
}

void CCameraObject::StopLevelStartSound()
{
	// 소리가 재생 중이었다면 정지 및 상태 초기화
	if (mIsLevelStartSound)
	{
		mAudio->Stop("LevelSelect");
		mIsLevelStartSound = false;
	}
}

