#include "pch.h"
#include "CMonsterObject.h"
#include <Engine/CSharedPtr.h>
#include <Engine/CRotationComponent.h>
#include <Engine/CMovementComponent.h>
#include <Engine/CStaticMeshComponent.h>
#include <Engine/CScene.h>

USINGNAMESPACE(Engine)

CMonsterObject::CMonsterObject()
{
}

CMonsterObject::CMonsterObject(const CMonsterObject& Prototype)
{
}

CMonsterObject::CMonsterObject(CMonsterObject&& Prototype) noexcept
{
}

CMonsterObject::~CMonsterObject()
{
}

BOOL CMonsterObject::Init()
{
	CSceneObject::Init();
	mRoot = CreateComponent<Engine::CStaticMeshComponent>();
	mRoot->SetMesh("CenterRect");
	mRoot->SetShader("ColorMeshShader");
	SetRootComponent(mRoot);

	mRoot->SetWorldScale(100.0f, 100.0f, 1.5f);

	return TRUE;
}

HRESULT CMonsterObject::Update(float DeltaTime)
{
	CSceneObject::Update(DeltaTime);


	return S_OK;
}

HRESULT CMonsterObject::PreRender(FLOAT DeltaTime)
{
	CSceneObject::PreRender(DeltaTime);

	return S_OK;
}

HRESULT CMonsterObject::Render(FLOAT DeltaTime)
{
	CSceneObject::Render(DeltaTime);

	return S_OK;
}

HRESULT CMonsterObject::PostRender(FLOAT DeltaTime)
{
	CSceneObject::PostRender(DeltaTime);

	return S_OK;
}
