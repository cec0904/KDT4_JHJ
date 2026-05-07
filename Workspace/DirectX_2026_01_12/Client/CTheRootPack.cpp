#include "pch.h"

#include <Engine/CSpriteComponent.h>
#include <Engine/CDevice.h>

#include "CTheRootPack.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTheRootPack::CTheRootPack()
	: CSceneUIObject()
{

}

CTheRootPack::CTheRootPack(const CTheRootPack& Prototype)
	: CSceneUIObject(Prototype)
{

}

CTheRootPack::CTheRootPack(CTheRootPack&& Prototype) noexcept
	: CSceneUIObject(Prototype)
{

}

CTheRootPack::~CTheRootPack()
{

}

BOOL CTheRootPack::Init()
{
	Engine::CSceneUIObject::Init();

	mSprite = CreateComponent<CSpriteComponent>();
	mSprite->SetTexture("Tex_Farm_TheRootPackFarm", TEXT("Texture\\Level\\Overworld\\UI\\overworld_farm_ui.png"));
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

BOOL CTheRootPack::Init(const char* FileName)
{
	CSceneUIObject::Init(FileName);

	return TRUE;
}

HRESULT CTheRootPack::PreUpdate(FLOAT DeltaTime)
{
	CSceneUIObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack::Update(FLOAT DeltaTime)
{
	CSceneUIObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack::PostUpdate(FLOAT DeltaTime)
{
	CSceneUIObject::PostUpdate(DeltaTime);


	return S_OK;
}

HRESULT CTheRootPack::Collision(FLOAT DeltaTime)
{
	CSceneUIObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack::PreRender(FLOAT DeltaTime)
{
	CSceneUIObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack::Render(FLOAT DeltaTime)
{
	CSceneUIObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CTheRootPack::PostRender(FLOAT DeltaTime)
{
	CSceneUIObject::PostRender(DeltaTime);

	return S_OK;
}

CTheRootPack* CTheRootPack::Clone()
{
	
	return new CTheRootPack(*this);
}

HRESULT CTheRootPack::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneUIObject::SceneDebugRender(DeltaTime);

	return S_OK;
}

void CTheRootPack::RenderUIEnable(const bool& _Active)
{
	if (mSprite)
	{
		mSprite->SetEnable(_Active);
	}
}

void CTheRootPack::PlayMenuUpSound()
{
	if (mAudio)
	{
		mAudio->Play("MenuUp");
	}
}
