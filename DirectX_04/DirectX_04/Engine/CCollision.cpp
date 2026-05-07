#include "pch.h"
#include "CCollision.h"

#include "CColliderAABB2D.h"
#include "CColliderSphere2D.h"


bool CCollision::CollisionAABB2DToAABB2D(FVector3D& HitPoint, CColliderAABB2D* Src, CColliderAABB2D* Dest)
{
	if (CollisionAABB2DToAABB2D(HitPoint, Src->GetBox(), Dest->GetBox()))
	{
		return true;
	}

	return false;
}

bool CCollision::CollisionSphere2DToSphere2D(FVector3D& HitPoint, CColliderSphere2D* Src, CColliderSphere2D* Dest)
{
	if (CollisionSphere2DToSphere2D(HitPoint,
		Src->GetWorldPosition(), Src->GetRadius(),
		Dest->GetWorldPosition(), Dest->GetRadius()))
	{
		return true;
	}

	return false;
}

bool CCollision::CollisionAABB2DToSphere2D(FVector3D& HitPoint, CColliderAABB2D* Src, CColliderSphere2D* Dest)
{
	if (CollisionAABB2DToSphere2D(HitPoint, Src->GetBox(), Dest->GetWorldPosition(), Dest->GetRadius()))
	{
		return true;
	}

	return false;
}

bool CCollision::CollisionAABB2DToAABB2D(FVector3D& HitPoint, const FAABB2D& Src, const FAABB2D& Dest)
{
	//AABB 충돌 
	//좌표
	if (Src.Min.x > Dest.Max.x)
	{
		// 충돌체 왼쪽이 노드의 오른쪽 보다 크다.
		return false;
	}
	else if (Dest.Min.x > Src.Max.x)
	{
		// 충돌체 오른쪽이 노드의 왼쪽보다 작다 
		return false;
	}
	else if (Src.Min.y > Dest.Max.y)
	{
		// 충돌체의 아래가 노드의 위보다 크다.
		return false;
	}
	else if (Dest.Min.y > Src.Max.y)
	{
		// 충돌체의 위가 노드의 아래보다 작다.
		return false;
	}

	//충돌했다!
	//충돌 좌표 
	FVector3D Min, Max;
	// 비교 ?	참 : 거짓
// 겹친부분의 최소 좌표
	Min.x = Src.Min.x > Dest.Min.x ? Src.Min.x : Dest.Min.x;
	Min.y = Src.Min.y > Dest.Min.y ? Src.Min.y : Dest.Min.y;

	// 겹친 부분의 최대 좌표 
	Max.x = Src.Max.x < Dest.Max.x ? Src.Max.x : Dest.Max.x;
	Max.y = Src.Max.y < Dest.Max.y ? Src.Max.y : Dest.Max.y;

	HitPoint.x = (Min.x + Max.x) * 0.5f;
	HitPoint.y = (Min.y + Max.y) * 0.5f;


	return true;
}

bool CCollision::CollisionSphere2DToSphere2D(FVector3D& HitPoint, const FVector3D& SrcCenter, float SrcRadius, const FVector3D& DestCenter, float DestRadius)
{
	//Src 와 Dest의 원충돌이 일어날것이다. 
	// 두 원의 중심간의 거리를 구한다. 
	float Dist = SrcCenter.Distance(DestCenter);

	//원충돌 했니? 
	// 두원점의 거리가 두 원의 반지름의 합보다 작니?
	if (Dist <= SrcRadius + DestRadius)
	{
		// 충돌 

		//충돌 지점의 길이의 절반을 구한다
		float Gap = SrcRadius + DestRadius - Dist;
		Gap *= 0.5;

		//두 중심을 잇는 방향 벡터를 구한다. 
		FVector3D Dir = DestCenter - SrcCenter;
		Dir.Normalize();	// Src 에서 Dest 가는 방향을 구했다. 

		HitPoint = SrcCenter + Dir * (SrcRadius - Gap);	// 충돌 사이 좌표 

		return true;
	}

	// 충돌안함!
	return false;
}

bool CCollision::CollisionAABB2DToSphere2D(FVector3D& HitPoint, const FAABB2D& Src, const FVector3D& DestCenter, float DestRadius)
{
	/// <summery>
	/// 1.쉽게 생각을 해보자
	/// 2.만약에 Sphere 중심점이 Rect 바깥에 있다.
	/// (이 정도 개념만 싸악 이해하면 될듯?)
	/// 3.원 중심에서 가장 가까운 점을 찾는다. 그것이 원의 반지름 보다 짦거나 같으면 충돌
	/// </summery>
	FVector3D Closest;
	Closest.x = std::max(Src.Min.x, std::min(DestCenter.x, Src.Max.x));
	Closest.y = std::max(Src.Min.y, std::min(DestCenter.y, Src.Max.y));

	// 2D 충돌이니까 z는 구할 필요 없음!
	Closest.z = DestCenter.z;

	/// <summery>
	/// 2. 그 점과 구(원) 중심 사이의 거리로 충돌 여부 판정
	/// </summery>
	float dx = DestCenter.x - Closest.x;
	float dy = DestCenter.y - Closest.y;
	float DistSq = dx * dx + dy * dy;
	float RadiusSq = DestRadius * DestRadius;

	/// <summery>
	/// 가장 가까운 점이 원의 반지름보다 큼(초과)
	/// 그러면 충돌 아님!
	/// </summery>
	if (DistSq > RadiusSq)
	{
		// 가장 가까운 점이 반지름 밖 => 충돌 없음
		return false;
	}

	///////////// 여기서 부터는 충돌이 맞으니까 HitPoint를 정한다 ///////////// 

	/// <summery>
	/// HitPoint 계산!
	/// Sphere을 내접원(즉 Rect의 내접원이라고 생각하고,), 즉 가상의 사각형!
	/// 그렇다면 사격형의 겹치는 부분을 구하고, 그 사각형의 정중앙이 HitPoint 이다! 
	/// </summery>
	FVector3D OverlapMin, OverlapMax;
	OverlapMin.x = std::max(Src.Min.x, DestCenter.x - DestRadius);
	OverlapMin.y = std::max(Src.Min.y, DestCenter.y - DestRadius);

	OverlapMax.x = std::min(Src.Max.x, DestCenter.x + DestRadius);
	OverlapMax.y = std::min(Src.Max.y, DestCenter.y + DestRadius);

	HitPoint.x = (OverlapMin.x + OverlapMax.x) * 0.5f;
	HitPoint.y = (OverlapMin.y + OverlapMax.y) * 0.5f;
	HitPoint.z = DestCenter.z;

	return true;
}