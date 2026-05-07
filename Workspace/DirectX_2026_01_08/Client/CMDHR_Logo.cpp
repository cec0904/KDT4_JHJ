#include "pch.h"
#include "CMDHR_Logo.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CMDHR_Logo::CMDHR_Logo()
	: CSceneObject()
{

}

CMDHR_Logo::CMDHR_Logo(const CMDHR_Logo& Prototype)
	:CSceneObject(Prototype)
{

}

CMDHR_Logo::CMDHR_Logo(CMDHR_Logo&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CMDHR_Logo::~CMDHR_Logo()
{

}

BOOL CMDHR_Logo::Init()
{
	CSceneObject::Init();

	MDHR_Logo_SoundOn(true);

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("DebugTex", TEXT("Texture\\Debug\\NSet.png"), 0);

	mSprite->SetTint(1, 1, 1);
	mSprite->SetOpacity(1.0f);
	mSprite->SetPivot(0.5f, 0.5f);
	mSprite->SetWorldPos(0.0f, 0.0f, 0.0f);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();
	mAnimation->AddSequence("MDHR_LOGO", 5.0f, 1.0f, false, false);
	mAnimation->ChangeAnimation("MDHR_LOGO");

	

	mSprite->SetWorldScale(1280.f, 720.f);
	mSprite->SetZOrder(Engine::Z_Order::Object);

	SetRootComponent(mSprite);

	return TRUE;
}

HRESULT CMDHR_Logo::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	if (mAnimation->IsAnimationEnd() && !Soundbool)
	{
		Soundbool = true;

		MDHR_Logo_SoundOn(false);
		m_bStartFadeOut = true;
		Title_SoundOn(true);
	}

	if (m_bStartFadeOut)
	{
		float currentOpacity = mSprite->GetOpacity();

		if (currentOpacity > 0.f)
		{
			currentOpacity -= DeltaTime;
			mSprite->SetOpacity(currentOpacity < 0.f ? 0.f : currentOpacity);
		}
	}


	return S_OK;
}

HRESULT CMDHR_Logo::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

bool CMDHR_Logo::IsAnimationEnd()
{
	if (!mAnimation)
	{
		ERR_MSG_BOX("mAnimation이 NULL 입니다.");

		return false;
	}
	else
	{
		if (mAnimation->IsAnimationEnd() == true)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
}

bool CMDHR_Logo::SetOpacity(float Opacity)
{
	if (!mSprite)
	{
		ERR_MSG_BOX("mSprite이 NULL 입니다.");

		return false;
	}
	else
	{
		mSprite->SetOpacity(Opacity);

		return true;
	}
}

bool CMDHR_Logo::MDHR_Logo_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->Play("MDHR_LOGO_STING");
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("BGM", 10);
	}
	else
	{
		ASSET_MGR->GetSoundManager()->Stop("MDHR_LOGO_STING");
	}

	return true;
}

bool CMDHR_Logo::Title_SoundOn(const bool& _SoundOn)
{
	if (_SoundOn)
	{
		ASSET_MGR->GetSoundManager()->Play("mus_dlc_title");
		//ASSET_MGR->GetSoundManager()->SetGroupVolume("BGM", 10);
	}
	else
	{
		ASSET_MGR->GetSoundManager()->Stop("mus_dlc_title");
	}

	return true;
}
