#include "pch.h"
#include "COverWorldMap_Brush_Left.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COverWorldMap_Brush_Left::COverWorldMap_Brush_Left()
    : CSceneObject()
{
}

COverWorldMap_Brush_Left::COverWorldMap_Brush_Left(const COverWorldMap_Brush_Left& Prototype)
    : CSceneObject(Prototype)
{
}

COverWorldMap_Brush_Left::COverWorldMap_Brush_Left(COverWorldMap_Brush_Left&& Prototype) noexcept
    : CSceneObject(Prototype)
{
}

COverWorldMap_Brush_Left::~COverWorldMap_Brush_Left()
{
}

BOOL COverWorldMap_Brush_Left::Init()
{
    CSceneObject::Init();

    this->mSprite = CreateComponent<Engine::CSpriteComponent>();
    this->mSprite->SetTexture("Tex_OverWorld_LeftBush");
    this->mSprite->SetWorldPos(0.0f, 0.0f);
    this->mSprite->SetWorldScale(854.f, 720.f);
    this->mSprite->SetPivot(0.5f, 0.5f);

    this->mSprite->SetTint(1.0f, 1.0f, 1.0f);
    this->mSprite->SetOpacity(mOpcity);

    this->mSprite->SetZOrder(Engine::Z_Order::BackgrountFrontLeftBrush);

    SetRootComponent(mSprite);

    return TRUE;
}

BOOL COverWorldMap_Brush_Left::Init(const char* FileName)
{
    CSceneObject::Init(FileName);


    return TRUE;
}

HRESULT COverWorldMap_Brush_Left::PreUpdate(FLOAT DeltaTime)
{
    CSceneObject::PreUpdate(DeltaTime);

    this->mSprite->SetOpacity(mOpcity);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::Update(FLOAT DeltaTime)
{
    CSceneObject::Update(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::PostUpdate(FLOAT DeltaTime)
{
    CSceneObject::PostUpdate(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::Collision(FLOAT DeltaTime)
{
    CSceneObject::Collision(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::PreRender(FLOAT DeltaTime)
{
    CSceneObject::PreRender(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::Render(FLOAT DeltaTime)
{
    CSceneObject::Render(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::PostRender(FLOAT DeltaTime)
{
    CSceneObject::PostRender(DeltaTime);

    return S_OK;
}

HRESULT COverWorldMap_Brush_Left::SceneDebugRender(FLOAT DeltaTime)
{
    CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
    ImGui::Begin("Left_Brush");
    ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
    ImGui::End();
#endif

    return S_OK;
}

COverWorldMap_Brush_Left* COverWorldMap_Brush_Left::Clone()
{
    return new COverWorldMap_Brush_Left(*this);
}
