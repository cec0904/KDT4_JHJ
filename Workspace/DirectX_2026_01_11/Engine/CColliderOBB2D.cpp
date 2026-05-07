#include "pch.h"

#include "CColliderOBB2D.h"

#include "CColliderAABB2D.h"
#include "CColliderSphere2D.h"
#include "CColliderLine2D.h"

#include "CColliderPixel.h"

#include "CCollision.h"

#include "CAssetManager.h"
#include "CMesh.h"
#include "CMeshManager.h"

CColliderOBB2D::CColliderOBB2D()
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::OBB2D;
	mBoxSize.x = 100.f;
	mBoxSize.y = 100.f;
}

CColliderOBB2D::CColliderOBB2D(const CColliderOBB2D& Prototype)
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::OBB2D;

	mBoxSize = Prototype.mBoxSize;
}

CColliderOBB2D::CColliderOBB2D(CColliderOBB2D&& Prototype) noexcept
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::OBB2D;

	mBoxSize = Prototype.mBoxSize;
}

CColliderOBB2D::~CColliderOBB2D()
{
}

BOOL CColliderOBB2D::Init()
{
	if (!CColliderBase::Init())
	{
		return false;
	}

#ifdef _DEBUG

	mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("FrameCenterRect");
	mEnableRotation = true;
#endif // _DEBUG


	return true;
}
BOOL CColliderOBB2D::Init(const char* FileName)
{
	if (!CColliderBase::Init(FileName))
	{
		return false;
	}

	return true;
}
HRESULT CColliderOBB2D::PreUpdate(FLOAT DeltaTime)
{
	CColliderBase::PreUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderOBB2D::Update(FLOAT DeltaTime)
{
	CColliderBase::Update(DeltaTime);

	//정보 넣기
	mBoxInfo.Center.x = m_WorldPostion.x;
	mBoxInfo.Center.y = m_WorldPostion.y;

	mBoxInfo.Axis[0].x = mAxis[ENUMCLASS(EAxis::X)].x;
	mBoxInfo.Axis[0].y = mAxis[ENUMCLASS(EAxis::X)].y;

	mBoxInfo.Axis[1].x = mAxis[ENUMCLASS(EAxis::Y)].x;
	mBoxInfo.Axis[1].y = mAxis[ENUMCLASS(EAxis::Y)].y;

	mBoxInfo.HalfSize = mBoxSize * 0.5;

	// 사각형을 구상하는 꼭지점 구하기
	FVector2D Pos[4];
	//좌상
	Pos[0] = mBoxInfo.Center - mBoxInfo.Axis[0] * mBoxInfo.HalfSize.x + mBoxInfo.Axis[1] * mBoxInfo.HalfSize.y;
	//좌하
	Pos[1] = mBoxInfo.Center - mBoxInfo.Axis[0] * mBoxInfo.HalfSize.x - mBoxInfo.Axis[1] * mBoxInfo.HalfSize.y;
	//우상
	Pos[2] = mBoxInfo.Center + mBoxInfo.Axis[0] * mBoxInfo.HalfSize.x + mBoxInfo.Axis[1] * mBoxInfo.HalfSize.y;
	//우하
	Pos[3] = mBoxInfo.Center + mBoxInfo.Axis[0] * mBoxInfo.HalfSize.x - mBoxInfo.Axis[1] * mBoxInfo.HalfSize.y;

	//4개의 꼭지점에서 가장 작은 X,Y 값을 Min, 가장 큰 X, Y값을 Max로 넣으면 된다. 

	//초기화 
	mMin.x = Pos[0].x;
	mMin.y = Pos[0].y;

	mMax.x = Pos[0].x;
	mMax.y = Pos[0].y;

	for (int i = 0; i < 4; ++i)
	{
		mMin.x = mMin.x > Pos[i].x ? Pos[i].x : mMin.x;
		mMin.y = mMin.y > Pos[i].y ? Pos[i].y : mMin.y;

		mMax.x = mMax.x < Pos[i].x ? Pos[i].x : mMax.x;
		mMax.y = mMax.y < Pos[i].y ? Pos[i].y : mMax.y;
	}

	//박스사이즈가 곳 ColliderBase 의 크기이다. 
	SetWorldScale(mBoxSize);

	return S_OK;
}

HRESULT CColliderOBB2D::PostUpdate(FLOAT DeltaTime)
{
	CColliderBase::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderOBB2D::Collision(FLOAT DeltaTime)
{
	CColliderBase::Collision(DeltaTime);

	return S_OK;
}
HRESULT CColliderOBB2D::PreRender(FLOAT DeltaTime)
{
	CColliderBase::PreRender(DeltaTime);

	return S_OK;
}
HRESULT CColliderOBB2D::Render(FLOAT DeltaTime)
{
	CColliderBase::Render(DeltaTime);

	return S_OK;
}
HRESULT CColliderOBB2D::PostRender(FLOAT DeltaTime)
{
	CColliderBase::PostRender(DeltaTime);

	return S_OK;
}

CColliderOBB2D* CColliderOBB2D::Clone()
{
	return new CColliderOBB2D(*this);
}

bool CColliderOBB2D::Collision(FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetColliderType() == EColliderType::Collider3D)
	{
		return false;
	}

	switch (Dest->GetColliderShape())
	{
	case EColliderShape::AABB2D:
	{
		//return CCollision::CollisionAABB2DToAABB2D(HitPoint, this, (CColliderOBB2D*)Dest);
		return CCollision::CollisionAABB2DToOBB2D(HitPoint, (CColliderAABB2D*)Dest, this);
		break;
	}
	case EColliderShape::Sphere2D:
	{
		//return CCollision::CollisionAABB2DToSphere2D(HitPoint, this, (CColliderSphere2D*)Dest);
		return CCollision::CollisionSphere2DToOBB2D(HitPoint, (CColliderSphere2D*)Dest, this);
		break;
	}
	case EColliderShape::OBB2D:
	{
		return CCollision::CollisionOBB2DToOBB2D(HitPoint, this, (CColliderOBB2D*)Dest);
		break;
	}
	case EColliderShape::Line2D:
	{
		return CCollision::CollisionLine2DToOBB2D(HitPoint, (CColliderLine2D*)Dest, this);
		break;
	}
	case EColliderShape::Pixel2D:
	{
		return CCollision::CollisionPixelToOBB2D(HitPoint, (CColliderPixel*)Dest, this);
		break;
	}
	default:
	{
#ifdef _DEBUG
		std::cout << "OBB2D" << std::endl;
		std::cout << "Collider Shape 미지원" << std::endl;
#endif // _DEBUG
		break;
	}
	}

	return false;
}