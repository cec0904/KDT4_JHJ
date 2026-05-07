#include "pch.h"

#include <Engine/CTexture.h>
#include <Engine/CScene.h>
#include <Engine/CAsset.h>
#include <Engine/CSceneAssetManager.h> 

#include "CTitlePressButton.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTitlePressButton::CTitlePressButton()
	: CSceneObject()
{
}

CTitlePressButton::CTitlePressButton(const CTitlePressButton& Prototype)
	: CSceneObject(Prototype)
{
}

CTitlePressButton::CTitlePressButton(CTitlePressButton&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CTitlePressButton::~CTitlePressButton()
{

}

BOOL CTitlePressButton::Init()
{
	__super::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();

	mSprite->SetTexture("Tex_Press_Start_Button", 0);
	mSprite->SetOpacity(1.0f);
	mSprite->SetPivot(0.5f, 0.5f);

	mSprite->SetWorldPos(0.f, 0.f, 0.0f);

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Press_Start_Button");

	FLOAT fWidth = static_cast<FLOAT>(pTexture->GetTexture()->Width);
	FLOAT fHeight = static_cast<FLOAT>(pTexture->GetTexture()->Height);

	mSprite->SetWorldScale(fWidth, fHeight, 0.0f);

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL CTitlePressButton::Init(const char* FileName)
{
	__super::Init(FileName);

	return TRUE;
}

HRESULT CTitlePressButton::Update(FLOAT DeltaTime)
{
	mTimeAcc += DeltaTime;

	// 주기가 지나면 리셋
	if (mTimeAcc >= mBlinkInterval)
	{
		mTimeAcc -= mBlinkInterval;
	}

	// 전반부(0~1.5초)는 보이고, 후반부(1.5~3초)는 안 보임
	if (mTimeAcc < mBlinkInterval * 0.5f)
	{
		mSprite->SetOpacity(1.0f); // 보임
	}
	else
	{
		mSprite->SetOpacity(0.0f); // 숨김
	}

	return S_OK;
}
