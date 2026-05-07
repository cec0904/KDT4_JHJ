#include "pch.h"
#include "COverWorldColMap.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COverWorldColMap::COverWorldColMap()
    : CSceneObject()
{
}

COverWorldColMap::COverWorldColMap(const COverWorldColMap& Prototype)
    : CSceneObject(Prototype)
{
}

COverWorldColMap::COverWorldColMap(COverWorldColMap&& Prototype) noexcept
    : CSceneObject(Prototype)
{
}

COverWorldColMap::~COverWorldColMap()
{
}

BOOL COverWorldColMap::Init()
{
    CSceneObject::Init();

    this->mSprite = CreateComponent<Engine::CSpriteComponent>();
    this->mSprite->SetTexture("Tex_OverWorld_ColMap");
    this->mSprite->SetWorldPos(0.0f, 0.0f);
    this->mSprite->SetWorldScale(4000.f, 2300.f);
    this->mSprite->SetPivot(0.5f, 0.5f);

    this->mSprite->SetTint(1.0f, 1.0f, 1.0f);
    this->mSprite->SetOpacity(1.0f);

    this->mSprite->SetZOrder(Engine::Z_Order::Pixel);

    SetRootComponent(mSprite);

    // 픽셀 충돌체 설정 
    this->mPixelCollider = CreateComponent<CColliderPixel>();


    this->mPixelCollider->SetPixelMap("Tex_OverWorld_ColMap");
    this->mPixelCollider->SetCollisionProfile("PixelCollision");

    // 충돌 조건 밀기
    this->mPixelCollider->ClearCollisionColors();

    // 0, 0, 0, 255{검은색, 알파값 255}
    this->mPixelCollider->AddCollisionColor(FPixelColor(0, 0, 0, 255));
    this->mPixelCollider->SetZOrder(Engine::Z_Order::Pixel);

    // 자식으로 추가
    this->mSprite->AddChild(mPixelCollider);

    return TRUE;
}

BOOL COverWorldColMap::Init(const char* FileName)
{
    CSceneObject::Init(FileName);


    return TRUE;
}

HRESULT COverWorldColMap::PreUpdate(FLOAT DeltaTime)
{
    CSceneObject::PreUpdate(DeltaTime);

    mSprite->SetOpacity(mOpcity);

    return S_OK;
}

HRESULT COverWorldColMap::Update(FLOAT DeltaTime)
{
    CSceneObject::Update(DeltaTime);

    return S_OK;
}

HRESULT COverWorldColMap::PostUpdate(FLOAT DeltaTime)
{
    CSceneObject::PostUpdate(DeltaTime);

    return S_OK;
}

HRESULT COverWorldColMap::Collision(FLOAT DeltaTime)
{
    CSceneObject::Collision(DeltaTime);

    return S_OK;
}

HRESULT COverWorldColMap::PreRender(FLOAT DeltaTime)
{
    CSceneObject::PreRender(DeltaTime);

    return S_OK;
}

HRESULT COverWorldColMap::Render(FLOAT DeltaTime)
{
    CSceneObject::Render(DeltaTime);

    return S_OK;
}

HRESULT COverWorldColMap::PostRender(FLOAT DeltaTime)
{
    CSceneObject::PostRender(DeltaTime);

    return S_OK;
}

HRESULT COverWorldColMap::SceneDebugRender(FLOAT DeltaTime)
{
    CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
    ImGui::Begin("Opacity");

    ImGui::SliderFloat("Opcity", &mOpcity, 0.0f, 1.0f);

    ImGui::End();
#endif // _DEBUG

    return S_OK;
}

COverWorldColMap* COverWorldColMap::Clone()
{
    return new COverWorldColMap(*this);
}
