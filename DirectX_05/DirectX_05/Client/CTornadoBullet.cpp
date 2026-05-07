#include "pch.h"

/// <summery>
/// For Engine
/// </summery>

#include <Engine/CSharedPtr.h>
#include "Engine/CStaticMeshComponent.h"

/// <summery>
/// For this
/// </summery>
#include "CTornadoBullet.h"


USINGNAMESPACE(Client)

CTornadoBullet::CTornadoBullet()
	: CSceneObject()
{
}

CTornadoBullet::CTornadoBullet(const CTornadoBullet& Prototype)
	: CSceneObject(Prototype)
{
}

CTornadoBullet::CTornadoBullet(CTornadoBullet&& Prototype) noexcept
	: CSceneObject(Prototype)
{
}

CTornadoBullet::~CTornadoBullet()
{
}

BOOL CTornadoBullet::Init()
{
	if (FALSE == __super::Init())
	{
		return FALSE;
	}

	mRoot = CreateComponent<CSceneComponent>();
	mPivot = CreateComponent<CSceneComponent>();
	mMesh = CreateComponent<CStaticMeshComponent>();

	mRoot->AddChild(mPivot);
	mPivot->AddChild(mMesh);

	mMesh->SetMesh("CenterRect");
	mMesh->SetShader("ColorMeshShader");
	mMesh->SetWorldScale(50.0f, 50.0f, 50.0f);
	mMesh->SetRelativePos(1.0f, 0.0f);

	SetRootComponent(mRoot);

	return true;
}

HRESULT CTornadoBullet::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	// 이동
	FVector3D Pos = mRoot->GetWorldPosition();
	Pos += mRoot->GetAxis(EAxis::Y) * mSpeed * DeltaTime;
	mRoot->SetWorldPos(Pos);

	FVector3D Rot = mPivot->GetWorldRotation();
	Rot.z += 360.0f * DeltaTime;

	// 수정 코드: Z축만 갱신(기존 X/Y 회전값 보존)
	mPivot->SetWorldRotationZ(Rot.z);

	return S_OK;
}
