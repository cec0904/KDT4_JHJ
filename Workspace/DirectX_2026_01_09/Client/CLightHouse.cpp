#include "pch.h"
#include "CLightHouse.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CLightHouse::CLightHouse()
	:CSceneObject()
{

}

CLightHouse::CLightHouse(const CLightHouse& Prototype)
	:CSceneObject(Prototype)
{

}

CLightHouse::CLightHouse(CLightHouse&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CLightHouse::~CLightHouse()
{

}

BOOL CLightHouse::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();


	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	mBody->SetBoxSize(130.0f, 146.0f);

	mSprite->SetTexture("Tex_CLightHouse");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mSprite->SetWorldScale(392.0f, 448.0f);

	mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL CLightHouse::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CLightHouse::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	this->mSprite->SetOpacity(mOpcity);

	return S_OK;
}

HRESULT CLightHouse::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CLightHouse::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CLightHouse::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CLightHouse::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CLightHouse::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CLightHouse::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CLightHouse* CLightHouse::Clone()
{
	return new CLightHouse(*this);
}

HRESULT CLightHouse::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("LightHouse");
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::End();
#endif

	return S_OK;
}
