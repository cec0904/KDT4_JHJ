#include "pch.h"

#include "CColliderLine2D.h"
#include "CColliderAABB2D.h"
#include "CColliderOBB2D.h"
#include "CColliderSphere2D.h"

#include "CColliderPixel.h"
#include "CCollision.h"

#include "CAssetManager.h"
#include "CMesh.h"
#include "CMeshManager.h"


USINGNAMESPACE(Engine)

CColliderLine2D::CColliderLine2D()
	: CColliderBase()
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Line2D;

#ifdef _DEBUG
	mEnableRotation = true;
#endif // _DEBUG
	
}

CColliderLine2D::CColliderLine2D(const CColliderLine2D& Prototype)
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Line2D;

}

CColliderLine2D::CColliderLine2D(CColliderLine2D&& Prototype) noexcept
	: CColliderBase(Prototype)
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Line2D;

}

CColliderLine2D::~CColliderLine2D()
{
}

void CColliderLine2D::SetLineAxis(EAxis Axis)
{
	mLineAxis = Axis;
	//
#ifdef _DEBUG

	//debug용 메쉬 설정 라인으로
	switch (mLineAxis)
	{
	case EAxis::X:
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("LineRight2D");
		break;
	case EAxis::Y:
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("LineUp2D");
		break;
	}
#endif // _DEBUG


}

BOOL CColliderLine2D::Init()
{
	if (!CColliderBase::Init())
	{
		return false;
	}

#ifdef _DEBUG

	//debug용 메쉬 설정 라인으로
	switch (mLineAxis)
	{
	case EAxis::X:
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("LineRight2D");
		break;
	case EAxis::Y:
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("LineUp2D");
		break;
	}

#endif // _DEBUG


	return true;
}
BOOL CColliderLine2D::Init(const char* FileName)
{
	if (!CColliderBase::Init(FileName))
	{
		return false;
	}

#ifdef _DEBUG

	//debug용 메쉬 설정 라인으로
	switch (mLineAxis)
	{
	case EAxis::X:
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("LineRight2D");
		break;
	case EAxis::Y:
		mMesh = CAssetManager::Get_Instance()->Get_MeshManger()->FindMesh("LineUp2D");
		break;
	}

#endif // _DEBUG


	return true;
}
HRESULT CColliderLine2D::PreUpdate(FLOAT DeltaTime)
{
	CColliderBase::PreUpdate(DeltaTime);


	return S_OK;
}

HRESULT CColliderLine2D::Update(FLOAT DeltaTime)
{
	CColliderBase::Update(DeltaTime);

	//시작 위치 지정 
	mLineInfo.Start.x = m_WorldPostion.x;
	mLineInfo.Start.y = m_WorldPostion.y;

	//끝 지점 지정
	//시작위치, 방향, 길이
	//  최종 가고싶은 지점 = 시작위치 + 방향 * 길이
	FVector2D Dir;
	Dir.x = mAxis[ENUMCLASS(mLineAxis)].x;
	Dir.y = mAxis[ENUMCLASS(mLineAxis)].y;

	//Dir 로그찍기
	//std::string Log = "Line2D Dir : " + std::to_string(Dir.x) + ", " + std::to_string(Dir.y);
	//CLog::PrintLog(Log);


	mLineInfo.End = mLineInfo.Start + Dir * mDist;

	// 쿼드 트리
	mMin.x = mLineInfo.Start.x < mLineInfo.End.x ? mLineInfo.Start.x : mLineInfo.End.x;
	mMin.y = mLineInfo.Start.y < mLineInfo.End.y ? mLineInfo.Start.y : mLineInfo.End.y;

	mMax.x = mLineInfo.Start.x > mLineInfo.End.x ? mLineInfo.Start.x : mLineInfo.End.x;
	mMax.y = mLineInfo.Start.y > mLineInfo.End.y ? mLineInfo.Start.y : mLineInfo.End.y;

	SetWorldScale(mDist, mDist, mDist);
	int i = 10;

	return S_OK;
}

HRESULT CColliderLine2D::PostUpdate(FLOAT DeltaTime)
{
	CColliderBase::PostUpdate(DeltaTime);

	return S_OK;
}

HRESULT CColliderLine2D::Collision(FLOAT DeltaTime)
{
	CColliderBase::Collision(DeltaTime);

	return S_OK;
}
HRESULT CColliderLine2D::PreRender(FLOAT DeltaTime)
{
	CColliderBase::PreRender(DeltaTime);

	return S_OK;
}
HRESULT CColliderLine2D::Render(FLOAT DeltaTime)
{
	CColliderBase::Render(DeltaTime);

	return S_OK;
}
HRESULT CColliderLine2D::PostRender(FLOAT DeltaTime)
{
	CColliderBase::PostRender(DeltaTime);

	return S_OK;
}

CColliderLine2D* CColliderLine2D::Clone()
{
	return new CColliderLine2D(*this);
}

bool CColliderLine2D::Collision(FVector3D& HitPoint, CColliderBase* Dest)
{
	if (Dest->GetColliderType() == EColliderType::Collider3D)
	{
		return false;
	}

	switch (Dest->GetColliderShape())
	{
	case EColliderShape::AABB2D:
	{
		return CCollision::CollisionLine2DToAABB2D(HitPoint, this, (CColliderAABB2D*)Dest);
		break;
	}
	case EColliderShape::Sphere2D:
	{
		return CCollision::CollisionLine2DToSphere2D(HitPoint, this, (CColliderSphere2D*)Dest);
		break;
	}
	case EColliderShape::OBB2D:
	{
		return CCollision::CollisionLine2DToOBB2D(HitPoint, this, (CColliderOBB2D*)Dest);
		break;
	}
	case EColliderShape::Line2D:
	{
		return CCollision::CollisionLine2DToLine2D(HitPoint, this, (CColliderLine2D*)Dest);
		break;
	}
	case EColliderShape::Pixel2D:
	{
		// Pixel과의 충돌은 Pixel쪽에서 처리하도록 하고, 인자 순서만 맞게 전달합니다.
		return CCollision::CollisionPixelToLine2D(HitPoint, (CColliderPixel*)Dest, this);
		break;
	}
	default:
	{
#ifdef _DEBUG
		std::cout << "Line2D" << std::endl;
		std::cout << "Collider Shape 미지원" << std::endl;
#endif // _DEBUG
		break;
	}
	}

	return false;
}
