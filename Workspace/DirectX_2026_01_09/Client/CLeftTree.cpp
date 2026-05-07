#include "pch.h"
#include "CLeftTree.h"

USINGNAMESPACE(Engine)
USINGNAMESPACE(Client)

CLeftTree::CLeftTree()
	:CSceneObject()
{
}

CLeftTree::CLeftTree(const CLeftTree& Prototype)
	:CSceneObject(Prototype)
{
}

CLeftTree::CLeftTree(CLeftTree&& Prototype) noexcept
	:CSceneObject(Prototype)
{
}

CLeftTree::~CLeftTree()
{
}

BOOL CLeftTree::Init()
{
	CSceneObject::Init();

	mSprite = CreateComponent<Engine::CSpriteComponent>();
	mBody = CreateComponent<Engine::CColliderOBB2D>();


	SetRootComponent(mSprite);

	//mSprite->AddChild(mBody);
	mSprite->SetPivot(0.5f, 0.5f);

	//mBody->SetBoxSize(100.0f, 100.f);

	mSprite->SetTexture("Tex_OverWorld_LeftTree");
	mSprite->SetTint(1.0f, 1.0f, 1.0f);
	mSprite->SetOpacity(1.0f);

	mSprite->SetWorldScale(259.0f, 487.0f);
	//mBody->SetCollisionProfile("STATIC_OBJECT");

	mSprite->SetZOrder(Engine::Z_Order::Object);

	//mBody->SetZOrder(Engine::Z_Order::Collider);

	return TRUE;
}

BOOL CLeftTree::Init(const char* FileName)
{
	CSceneObject::Init(FileName);

	return TRUE;
}

HRESULT CLeftTree::PreUpdate(FLOAT DeltaTime)
{
	CSceneObject::PreUpdate(DeltaTime);

	this->mSprite->SetOpacity(mOpcity);

	return S_OK;
}

HRESULT CLeftTree::Update(FLOAT DeltaTime)
{
	CSceneObject::Update(DeltaTime);

	return S_OK;
}

HRESULT CLeftTree::PostUpdate(FLOAT DeltaTime)
{
	CSceneObject::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CLeftTree::Collision(FLOAT DeltaTime)
{
	CSceneObject::Collision(DeltaTime);

	return S_OK;
}

HRESULT CLeftTree::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CLeftTree::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CLeftTree::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}

CLeftTree* CLeftTree::Clone()
{
	return new CLeftTree(*this);
}

HRESULT CLeftTree::SceneDebugRender(FLOAT DeltaTime)
{
	CSceneObject::SceneDebugRender(DeltaTime);

#ifdef _DEBUG
	ImGui::Begin("Left_Tree");
	ImGui::SliderFloat("Opacity", &mOpcity, 0.0f, 1.0f);
	ImGui::End();
#endif

	return S_OK;
}
