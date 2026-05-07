#include "pch.h"
#include "CCupHeadHouse.h"

CCupHeadHouse::CCupHeadHouse()
	:CSceneObject()
{

}

CCupHeadHouse::CCupHeadHouse(const CCupHeadHouse& Prototype)
	:CSceneObject(Prototype)
{

}

CCupHeadHouse::CCupHeadHouse(CCupHeadHouse&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CCupHeadHouse::~CCupHeadHouse()
{

}

BOOL CCupHeadHouse::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderAABB2D>();


	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	mBody->SetBoxSize(200.0f, 128.0f);

	mSprite->SetTexture("Tex_BlueBox");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("CCUPHEAD_HOUSE", 0.5f, 1.0f, true, false);

	mAnimation->ChangeAnimation("CCUPHEAD_HOUSE");

	mSprite->SetWorldScale(512.0f, 512.0f);
	mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);


	return TRUE;
}

BOOL CCupHeadHouse::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CCupHeadHouse::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCupHeadHouse::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CCupHeadHouse::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CCupHeadHouse::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CCupHeadHouse::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CCupHeadHouse::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CCupHeadHouse::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CCupHeadHouse* CCupHeadHouse::Clone()
{
	return new CCupHeadHouse(*this);
}

HRESULT CCupHeadHouse::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
