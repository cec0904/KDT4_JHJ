#include "pch.h"

#include <Engine/CTexture.h>
#include <Engine/CScene.h>
#include <Engine/CAsset.h>
#include <Engine/CSceneAssetManager.h> 

#include "CTutorialCollisionMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CTutorialCollisionMap::CTutorialCollisionMap()
	:CSceneObject()
{

}

CTutorialCollisionMap::~CTutorialCollisionMap()
{

}

CTutorialCollisionMap::CTutorialCollisionMap(CTutorialCollisionMap&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CTutorialCollisionMap::CTutorialCollisionMap(const CTutorialCollisionMap& Prototype)
	:CSceneObject(Prototype)
{

}

BOOL CTutorialCollisionMap::Init()
{
	__super::Init();

	this->mSprite = CreateComponent<Engine::CSpriteComponent>();

	{
		//mRoot->SetTexture("BonoBono", TEXT("Texture/BonoBono.png"), 0);
		////mRoot->AddTexture(0, "BonoBono", TEXT("Texture/Level/TitleLevel/Title_Background.png"), 0);
		//mRoot->SetTint(1.f, 1.f, 1.f);
		//mRoot->SetPivot(0.5f, 0.5f);
		//mRoot->SetOpacity(mOpacity);
	}

	this->mSprite->SetTexture("Tex_Tutorial_ColMap", 0);
	this->mSprite->SetTint(1.f, 1.f, 1.f);
	this->mSprite->SetPivot(0.5f, 0.5f);
	this->mSprite->SetZOrder(Engine::Z_Order::Pixel);

	CTexture* pTexture = m_Scene->GetAssetManager()->FindTexture("Tex_Tutorial_ColMap");
	if (pTexture)
	{
		const FTextureInfo* texInfo = pTexture->GetTexture(0);
		FLOAT fWidth = static_cast<FLOAT>(texInfo->Width);
		FLOAT fHeight = static_cast<FLOAT>(texInfo->Height);
		this->mSprite->SetWorldScale(fWidth, fHeight, 0.0f);
	}

	SetRootComponent(this->mSprite);

	// 픽셀 충돌체 설정 
	this->mPixelCollider = CreateComponent<CColliderPixel>();
	this->mDropthroughPlatformPixelCollider = CreateComponent<CColliderPixel>();
	

	this->mPixelCollider->SetPixelMap("Tex_Tutorial_ColMap");
	this->mDropthroughPlatformPixelCollider->SetPixelMap("Tex_Tutorial_ColMap");
	this->mPixelCollider->SetCollisionProfile("PixelCollision");
	this->mDropthroughPlatformPixelCollider->SetCollisionProfile("Through_PixelCollision");

	// 충돌 조건 밀기
	this->mPixelCollider->ClearCollisionColors();
	this->mDropthroughPlatformPixelCollider->ClearCollisionColors();

	// 0, 0, 0, 255{검은색, 알파값 255}
	this->mPixelCollider->AddCollisionColor(FPixelColor(0, 0, 0, 255));
	this->mDropthroughPlatformPixelCollider->AddCollisionColor(FPixelColor(0, 0, 255, 255));
	this->mPixelCollider->SetZOrder(Engine::Z_Order::Pixel);
	this->mDropthroughPlatformPixelCollider->SetZOrder(Engine::Z_Order::Pixel);

	


	// 자식으로 추가
	this->mSprite->AddChild(mPixelCollider);
	this->mSprite->AddChild(mDropthroughPlatformPixelCollider);
	

	return TRUE;
}

BOOL CTutorialCollisionMap::Init(const char* FileName)
{
	__super::Init(FileName);


	return TRUE;
}

HRESULT CTutorialCollisionMap::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	mSprite->SetOpacity(mOpcity);

	return S_OK;
}

HRESULT CTutorialCollisionMap::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);


	return S_OK;
}

HRESULT CTutorialCollisionMap::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

HRESULT CTutorialCollisionMap::SceneDebugRender(FLOAT DeltaTime)
{
	__super::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("Opacity");

	ImGui::SliderFloat("Opcity", &mOpcity, 0.0f, 1.0f);

	ImGui::End();
#endif // _DEBUG


	return S_OK;
}


