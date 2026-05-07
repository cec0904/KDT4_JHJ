#include "pch.h"
#include "CScene.h"

#include "CColliderAABB2D.h"
#include "CColliderOBB2D.h"
#include "CColliderSphere2D.h"
#include "CColliderLine2D.h"

#include "CColliderPixel.h"

#include "CCollision.h"


#include "CTransformCBuffer.h"
#include "CColliderCBuffer.h"

#include "CMesh.h"
#include "CMeshManager.h"

#include "CShader.h"
#include "CShaderManager.h"

#include "CAssetManager.h"
#include "CCameraManager.h"


USINGNAMESPACE(Engine)

CColliderAABB2D::CColliderAABB2D()
	: CColliderBase()
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::AABB2D;
	mBoxSize.x = 100.f;
	mBoxSize.y = 100.f;
}

CColliderAABB2D::CColliderAABB2D(const CColliderAABB2D& Prototype)
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::AABB2D;

	mBoxSize = Prototype.mBoxSize;
}

CColliderAABB2D::CColliderAABB2D(CColliderAABB2D&& Prototype) noexcept
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::AABB2D;

	mBoxSize = Prototype.mBoxSize;
}

CColliderAABB2D::~CColliderAABB2D()
{
	/*SAFE_DELETE(mTransformCBuffer);
	SAFE_DELETE(mCBuffer);*/
}

BOOL CColliderAABB2D::Init()
{
	if (!__super::Init())
	{
		return FALSE;
	}

#if defined(_DEBUG)
	mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("FrameCenterRect");
#endif

	return TRUE;
}

BOOL CColliderAABB2D::Init(const char* FileName)
{
	if (!__super::Init(FileName))
	{
		return FALSE;
	}

#if defined(_DEBUG)
	mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("FrameCenterRect");
#endif

	return TRUE;
}

HRESULT CColliderAABB2D::PreUpdate(FLOAT DeltaTime)
{
	__super::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderAABB2D::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	//충돌체의 좌표값 구하기!

	mAABB.Min.x = m_WorldPostion.x - mBoxSize.x * 0.5f;
	mAABB.Min.y = m_WorldPostion.y - mBoxSize.y * 0.5f;

	mAABB.Max.x = m_WorldPostion.x + mBoxSize.x * 0.5f;
	mAABB.Max.y = m_WorldPostion.y + mBoxSize.y * 0.5f;

	mMin.x = mAABB.Min.x;
	mMin.y = mAABB.Min.y;
	mMax.x = mAABB.Max.x;
	mMax.y = mAABB.Max.y;

	//박스사이즈가 곳 ColliderBase 의 크기이다. 
	SetWorldScale(mBoxSize);

	return S_OK;
}

HRESULT CColliderAABB2D::PostUpdate(FLOAT DeltaTime)
{
	__super::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderAABB2D::Collision(FLOAT DeltaTime)
{
	__super::Collision(DeltaTime);

	return S_OK;
}

HRESULT CColliderAABB2D::PreRender(FLOAT DeltaTime)
{
	__super::PreRender(DeltaTime);



	return S_OK;
}

HRESULT CColliderAABB2D::Render(FLOAT DeltaTime)
{
	__super::Render(DeltaTime);



	return S_OK;
}

HRESULT CColliderAABB2D::PostRender(FLOAT DeltaTime)
{
	__super::PostRender(DeltaTime);

	return S_OK;
}

CColliderAABB2D* CColliderAABB2D::Clone()
{
	return new CColliderAABB2D(*this);
}

bool CColliderAABB2D::Collision(FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetColliderType() == EColliderType::Collider3D)
	{
		return false;
	}

	switch (Dest->GetColliderShape())
	{
	case EColliderShape::AABB2D:
	{

		return CCollision::CollisionAABB2DToAABB2D(HitPoint, this, (CColliderAABB2D*)Dest);
		break;
	}
	case EColliderShape::Sphere2D:
	{
		return CCollision::CollisionAABB2DToSphere2D(HitPoint, this, (CColliderSphere2D*)Dest);
		break;
	}
	case EColliderShape::OBB2D:
	{
		return CCollision::CollisionAABB2DToOBB2D(HitPoint, this, (CColliderOBB2D*)Dest);
		break;
	}
	case EColliderShape::Line2D:
	{
		return CCollision::CollisionLine2DToAABB2D(HitPoint, (CColliderLine2D*)Dest, this);
		break;
	}
	case EColliderShape::Pixel2D:
	{
		return CCollision::CollisionPixelToAABB2D(HitPoint, (CColliderPixel*)Dest, this);
		break;
	}
	default:
	{
		std::cout << "AABB2D" << std::endl;
		std::cout << "Collider Shape 미지원" << std::endl;
		break;
	}
	}

	return false;
}
