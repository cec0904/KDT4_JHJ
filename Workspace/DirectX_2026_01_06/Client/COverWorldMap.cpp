#include "pch.h"
#include "COverWorldMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COverWorldMap::COverWorldMap()
    : CSceneObject()
{
}

COverWorldMap::COverWorldMap(const COverWorldMap& Prototype)
    : CSceneObject(Prototype)
{
}

COverWorldMap::COverWorldMap(COverWorldMap&& Prototype) noexcept
    : CSceneObject(Prototype)
{
}

COverWorldMap::~COverWorldMap()
{
}

BOOL COverWorldMap::Init()
{
    CSceneObject::Init();

    this->mSprite = CreateComponent<Engine::CSpriteComponent>();
    this->mSprite->SetTexture("Tex_Overworld_Map", 0);
    this->mSprite->SetTint(1.f, 1.f, 1.f);
    this->mSprite->SetPivot(0.5f, 0.5f);
    this->mSprite->SetZOrder(Engine::Z_Order::Background);
    this->mSprite->SetWorldScale(4000.f, 2300.f);

    SetRootComponent(mSprite);

    return TRUE;
}

BOOL COverWorldMap::Init(const char* FileName)
{
    CSceneObject::Init(FileName);


    return TRUE;
}

HRESULT COverWorldMap::PreUpdate(FLOAT DeltaTime)
{
    CSceneObject::PreUpdate(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::Update(FLOAT DeltaTime)
{
    CSceneObject::Update(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::PostUpdate(FLOAT DeltaTime)
{
    CSceneObject::PostUpdate(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::Collision(FLOAT DeltaTime)
{
    CSceneObject::Collision(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::PreRender(FLOAT DeltaTime)
{
    CSceneObject::PreRender(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::Render(FLOAT DeltaTime)
{
    CSceneObject::Render(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::PostRender(FLOAT DeltaTime)
{
    CSceneObject::PostRender(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap::SceneDebugRender(FLOAT DeltaTime)
{
    CSceneObject::SceneDebugRender(DeltaTime);

    return S_OK;
}

COverWorldMap* COverWorldMap::Clone()
{
    return new COverWorldMap(*this);
}
