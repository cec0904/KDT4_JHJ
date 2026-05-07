#include "pch.h"
#include "CDock.h"


USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CDock::CDock()
    :CSceneObject()
{

}

CDock::CDock(const CDock& Prototype)
    :CSceneObject(Prototype)
{

}

CDock::CDock(CDock&& Prototype) noexcept
    :CSceneObject(Prototype)
{

}

CDock::~CDock()
{

}

BOOL CDock::Init()
{
    CSceneObject::Init();

    mSprite = CreateComponent<Engine::CSpriteComponent>();
    mBody = CreateComponent<Engine::CColliderOBB2D>();


    SetRootComponent(mSprite);

    mSprite->AddChild(mBody);
    mSprite->SetPivot(0.5f, 0.5f);

    mBody->SetBoxSize(100.0f, 100.f);

    mSprite->SetTexture("Tex_CDock");
    mSprite->SetTint(1.0f, 1.0f, 1.0f);
    mSprite->SetOpacity(1.0f);

    mSprite->SetWorldScale(190.0f, 230.0f);
    mBody->SetCollisionProfile("STATIC_OBJECT");

    mSprite->SetZOrder(Engine::Z_Order::Object);

    mBody->SetZOrder(Engine::Z_Order::Collider);

    return TRUE;
}

BOOL CDock::Init(const char* FileName)
{
    CSceneObject::Init(FileName);

    return TRUE;
}

HRESULT CDock::PreUpdate(FLOAT DeltaTime)
{
    CSceneObject::PreUpdate(DeltaTime);

    return S_OK;
}

HRESULT CDock::Update(FLOAT DeltaTime)
{
    CSceneObject::Update(DeltaTime);

    return S_OK;
}

HRESULT CDock::PostUpdate(FLOAT DeltaTime)
{
    CSceneObject::PostUpdate(DeltaTime);

    return S_OK;
}

HRESULT CDock::Collision(FLOAT DeltaTime)
{
    CSceneObject::Collision(DeltaTime);

    return S_OK;
}

HRESULT CDock::PreRender(FLOAT DeltaTime)
{
    CSceneObject::PreRender(DeltaTime);

    return S_OK;
}

HRESULT CDock::Render(FLOAT DeltaTime)
{
    CSceneObject::Render(DeltaTime);

    return S_OK;
}

HRESULT CDock::PostRender(FLOAT DeltaTime)
{
    CSceneObject::PostRender(DeltaTime);

    return S_OK;
}

CDock* CDock::Clone()
{
    return new CDock(*this);
}

HRESULT CDock::SceneDebugRender(FLOAT DeltaTime)
{
    CSceneObject::SceneDebugRender(DeltaTime);

    return S_OK;
}
