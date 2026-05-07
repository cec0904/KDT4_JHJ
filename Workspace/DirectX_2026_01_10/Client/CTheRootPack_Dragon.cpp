#include "pch.h"

#include <Engine/CSpriteComponent.h>
#include <Engine/CDevice.h>

#include "CTheRootPack_Dragon.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTheRootPack_Dragon::CTheRootPack_Dragon()
	: CSceneUIObject()
{

}

CTheRootPack_Dragon::CTheRootPack_Dragon(const CTheRootPack_Dragon& Prototype)
	: CSceneUIObject(Prototype)
{

}

CTheRootPack_Dragon::CTheRootPack_Dragon(CTheRootPack_Dragon&& Prototype) noexcept
	: CSceneUIObject(Prototype)
{

}

CTheRootPack_Dragon::~CTheRootPack_Dragon()
{

}

BOOL CTheRootPack_Dragon::Init()
{
	Engine::CSceneUIObject::Init();

	mSprite = CreateComponent<CSpriteComponent>();
	mSprite->SetTexture("Tex_DragonTower_TheRootPackDragonTower", TEXT("Texture\\Level\\Overworld\\UI\\overworld_dragon_ui.png"));
	mSprite->SetPivot({ 0.5f, 0.5f });
	mSprite->SetOpacity(1.0f);

	SetRootComponent(mSprite);

	mAudio = CreateComponent<CAudioComponent>();
	mAudio->AddSound("MenuUp", "worldmap_menu_up", false);

	const float Width = static_cast<float>(CDevice::Get_Instance()->GetResolution().Width);
	const float Height = static_cast<float>(CDevice::Get_Instance()->GetResolution().Height);

	mSprite->SetWorldScale(static_cast<float>(Width), static_cast<float>(Height));

	mSprite->SetEnable(FALSE);

	return TRUE;
}

BOOL CTheRootPack_Dragon::Init(const char* FileName)
{
	CSceneUIObject::Init(FileName);

	return TRUE;
}

HRESULT CTheRootPack_Dragon::PreUpdate(FLOAT DeltaTime)
{
	CSceneUIObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack_Dragon::Update(FLOAT DeltaTime)
{
	CSceneUIObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack_Dragon::PostUpdate(FLOAT DeltaTime)
{
	CSceneUIObject::PostUpdate(DeltaTime);


	return S_OK;
}

HRESULT CTheRootPack_Dragon::Collision(FLOAT DeltaTime)
{
	CSceneUIObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack_Dragon::PreRender(FLOAT DeltaTime)
{
	CSceneUIObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack_Dragon::Render(FLOAT DeltaTime)
{
	CSceneUIObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack_Dragon::PostRender(FLOAT DeltaTime)
{
	CSceneUIObject::PostRender(DeltaTime);

	return S_OK;
}

CTheRootPack_Dragon* CTheRootPack_Dragon::Clone()
{

	return new CTheRootPack_Dragon(*this);
}

HRESULT CTheRootPack_Dragon::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneUIObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CTheRootPack_Dragon::RenderUIEnable(const bool& _Active)
{
	if (mSprite)
	{
		mSprite->SetEnable(_Active);
	}
}

void CTheRootPack_Dragon::PlayMenuUpSound()
{
	if (mAudio)
	{
		mAudio->Play("MenuUp");
	}
}
