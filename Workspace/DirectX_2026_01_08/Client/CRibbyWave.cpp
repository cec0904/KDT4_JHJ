#include "pch.h"
#include "CRibbyWave.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CRibbyWave::CRibbyWave()
	:CSceneObject()
{

}

CRibbyWave::CRibbyWave(const CRibbyWave& Prototype)
	:CSceneObject(Prototype)
{

}

CRibbyWave::CRibbyWave(CRibbyWave&& Prototype) noexcept
	:CSceneObject(Prototype)
{

}

CRibbyWave::~CRibbyWave()
{

}

BOOL CRibbyWave::Init()
{
	CSceneObject::Init();
	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();


	SetRootComponent(mSprite);

	mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	mBody->SetBoxSize(30.0f, 30.0f);

	mSprite->SetTexture("Tex_BlueBox");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mAnimation = mSprite->CreateAnimation2D<CAnimation2D>();

	mAnimation->AddSequence("RIBBY_WAVE", 0.5f, 1.0f, true, false);

	mAnimation->ChangeAnimation("RIBBY_WAVE");

	mSprite->SetWorldScale(512.0f, 512.0f);
	mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL CRibbyWave::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CRibbyWave::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CRibbyWave::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CRibbyWave::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CRibbyWave::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CRibbyWave::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CRibbyWave::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CRibbyWave::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CRibbyWave* CRibbyWave::Clone()
{
	return new CRibbyWave(*this);
}

HRESULT CRibbyWave::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

	return S_OK;
}
