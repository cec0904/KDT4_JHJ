#include "pch.h"
#include "CBoat.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CBoat::CBoat()
    :CSceneObject()
{

}

CBoat::CBoat(const CBoat& Prototype)
    :CSceneObject(Prototype)
{

}

CBoat::CBoat(CBoat&& Prototype) noexcept
    :CSceneObject(Prototype)
{

}

CBoat::~CBoat()
{

}

BOOL CBoat::Init()
{
    CSceneObject::Init();

    mSprite = CreateComponent<Engine::CSpriteComponent>();
    mBody = CreateComponent<Engine::CColliderOBB2D>();


    SetRootComponent(mSprite);

    mSprite->AddChild(mBody);
    mSprite->SetPivot(0.5f, 0.5f);

    mBody->SetBoxSize(130.0f, 146.0f);

    mSprite->SetTexture("Tex_CBoat");
    mSprite->SetTint(1.0f, 1.0f, 1.0f);
    mSprite->SetOpacity(1.0f);

    mSprite->SetWorldScale(130.0f, 146.0f);
    mBody->SetCollisionProfile("STATIC_OBJECT");

    mSprite->SetZOrder(Engine::Z_Order::Object);

    mBody->SetZOrder(Engine::Z_Order::Collider);

    return TRUE;
}

BOOL CBoat::Init(const char* FileName)
{
    CSceneObject::Init(FileName);

    return TRUE;
}

HRESULT CBoat::PreUpdate(FLOAT DeltaTime)
{
    CSceneObject::PreUpdate(DeltaTime);

    return S_OK;
}

HRESULT CBoat::Update(FLOAT DeltaTime)
{
    CSceneObject::Update(DeltaTime);

    return S_OK;
}

HRESULT CBoat::PostUpdate(FLOAT DeltaTime)
{
    CSceneObject::PostUpdate(DeltaTime);

    return S_OK;
}

HRESULT CBoat::Collision(FLOAT DeltaTime)
{
    CSceneObject::Collision(DeltaTime);

    return S_OK;
}

HRESULT CBoat::PreRender(FLOAT DeltaTime)
{
    CSceneObject::PreRender(DeltaTime);

    return S_OK;
}

HRESULT CBoat::Render(FLOAT DeltaTime)
{
    CSceneObject::Render(DeltaTime);

    return S_OK;
}

HRESULT CBoat::PostRender(FLOAT DeltaTime)
{
    CSceneObject::PostRender(DeltaTime);

    return S_OK;
}

CBoat* CBoat::Clone()
{
    return new CBoat(*this);
}

HRESULT CBoat::SceneDebugRender(FLOAT DeltaTime)
{
    CSceneObject::SceneDebugRender(DeltaTime);

    return S_OK;
}
