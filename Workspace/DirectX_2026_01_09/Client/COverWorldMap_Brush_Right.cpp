#include "pch.h"
#include "COverWorldMap_Brush_Right.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

COverWorldMap_Brush_Right::COverWorldMap_Brush_Right()
	:CSceneObject()
{
}

COverWorldMap_Brush_Right::COverWorldMap_Brush_Right(const COverWorldMap_Brush_Right& Prototype)
	:CSceneObject(Prototype)
{
}

COverWorldMap_Brush_Right::COverWorldMap_Brush_Right(COverWorldMap_Brush_Right&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

COverWorldMap_Brush_Right::~COverWorldMap_Brush_Right()
{
}

BOOL COverWorldMap_Brush_Right::Init()
{
	CSceneObject::Init();

	this->mSprite = CreateComponent<Engine::CSpriteComponent>();
	this->mSprite->SetTexture("Tex_OverWorld_RightBush");
	this->mSprite->SetWorldPos(0.0f, 0.0f);
	this->mSprite->SetWorldScale(1581.f, 1672.f);
	this->mSprite->SetPivot(0.5f, 0.5f);

	this->mSprite->SetTint(1.0f, 1.0f, 1.0f);
	this->mSprite->SetOpacity(mOpcity);

	this->mSprite->SetZOrder(Engine::Z_Order::BackgrountFrontLeftBrush);

	SetRootComponent(mSprite);

	return TRUE;
}

BOOL COverWorldMap_Brush_Right::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT COverWorldMap_Brush_Right::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);


	this->mSprite->SetOpacity(mOpcity);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

HRESULT COverWorldMap_Brush_Right::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("Right_Brush");
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::End();
#endif

	return S_OK;
}

COverWorldMap_Brush_Right* COverWorldMap_Brush_Right::Clone()
{
	return new COverWorldMap_Brush_Right(*this);
}
