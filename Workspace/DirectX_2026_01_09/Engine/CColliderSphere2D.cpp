#include "pch.h"
#include "CColliderSphere2D.h"
#include "CCollision.h"
#include "CAssetManager.h"
#include "CMesh.h"
#include "CMeshManager.h"

#include "CColliderAABB2D.h"
#include "CColliderOBB2D.h"
#include "CColliderLine2D.h"

#include "CColliderPixel.h"

USINGNAMESPACE(Engine)

CColliderSphere2D::CColliderSphere2D()
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Sphere2D;
}

CColliderSphere2D::CColliderSphere2D(const CColliderSphere2D& Prototype)
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Sphere2D;

}

CColliderSphere2D::CColliderSphere2D(CColliderSphere2D&& Prototype) noexcept
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Sphere2D;

}

CColliderSphere2D::~CColliderSphere2D()
{
	/*SAFE_DELETE(mTransformCBuffer);
	SAFE_DELETE(mCBuffer);*/
}

BOOL CColliderSphere2D::Init()
{
	if (!CColliderBase::Init())
	{
		return false;
	}

#ifdef _DEBUG

	mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("FrameSphere2D");

#endif // _DEBUG


	return true;
}
BOOL CColliderSphere2D::Init(const char* FileName)
{
	if (!CColliderBase::Init(FileName))
	{
		return false;
	}

	return true;
}
HRESULT CColliderSphere2D::PreUpdate(FLOAT DeltaTime)
{
	CColliderBase::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderSphere2D::Update(FLOAT DeltaTime)
{
	CColliderBase::Update(DeltaTime);

	//충돌체의 좌표값 구하기!
	// 
	mMin.x = m_WorldPostion.x - mRadius;
	mMin.y = m_WorldPostion.y - mRadius;

	mMax.x = m_WorldPostion.x + mRadius;
	mMax.y = m_WorldPostion.y + mRadius;

	//내접원을 가지는 사각혀의 한변의 길이는 지름이랑 같다. 
	// 지름 = 반지름 * 2
	SetWorldScale(FVector2D(mRadius * 2.f, mRadius * 2.f));

	return S_OK;
}

HRESULT CColliderSphere2D::PostUpdate(FLOAT DeltaTime)
{
	CColliderBase::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderSphere2D::Collision(FLOAT DeltaTime)
{
	CColliderBase::Collision(DeltaTime);

	return S_OK;
}
HRESULT CColliderSphere2D::PreRender(FLOAT DeltaTime)
{
	CColliderBase::PreRender(DeltaTime);

	return S_OK;
}
HRESULT CColliderSphere2D::Render(FLOAT DeltaTime)
{
	CColliderBase::Render(DeltaTime);

	return S_OK;
}
HRESULT CColliderSphere2D::PostRender(FLOAT DeltaTime)
{
	CColliderBase::PostRender(DeltaTime);

	return S_OK;
}

CColliderSphere2D* CColliderSphere2D::Clone()
{
	return new CColliderSphere2D(*this);
}

bool CColliderSphere2D::Collision(FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetColliderType() == EColliderType::Collider3D)
	{
		return false;
	}

	switch (Dest->GetColliderShape())
	{
	case EColliderShape::AABB2D:
	{
		/// <summery>
		/// 충돌된 모양의 정보가 AABB2D야?(즉 박스야?)
		/// 즉 Rect먼저, 자신(Sphere) 이렇게
		/// </summery>
		/*return CCollision::CollisionAABB2DToAABB2D(HitPoint, this, (CColliderAABB2D*)Dest);*/
		return CCollision::CollisionAABB2DToSphere2D(HitPoint, (CColliderAABB2D*)Dest, this);
		break;
	}
	case EColliderShape::Sphere2D:
	{
		/// <summery>
		/// Sphere vs Sphere 둘다 나이기에 상관이 없다.(순서는)
		/// </summery>
		return CCollision::CollisionSphere2DToSphere2D(HitPoint, this, (CColliderSphere2D*)Dest);
		break;
	}
	case EColliderShape::OBB2D:
	{
		return CCollision::CollisionSphere2DToOBB2D(HitPoint, this, (CColliderOBB2D*)Dest);
		break;
	}
	case EColliderShape::Line2D:
	{
		return CCollision::CollisionLine2DToSphere2D(HitPoint, (CColliderLine2D*)Dest, this);
		break;
	}
	case EColliderShape::Pixel2D:
	{
		return CCollision::CollisionPixelToSphere2D(HitPoint, (CColliderPixel*)Dest, this);
		break;
	}
	default:
	{
#ifdef _DEBUG
		std::cout << "Sphere2D" << std::endl;
		std::cout << "Collider Shape 미지원" << std::endl;
#endif // _DEBUG
		break;
	}
	}

	return false;
}
