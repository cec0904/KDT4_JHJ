#include "pch.h"

#include "CColliderAABB2D.h"
#include "CColliderOBB2D.h"
#include "CColliderSphere2D.h"

#include "CColliderLine2D.h"

#include "CColliderPixel.h"
#include "CCollision.h"
#include "CScene.h"
#include "CAssetManager.h"
#include "CTextureManager.h"
#include "CTexture.h"

CColliderPixel::CColliderPixel()
{
	mColliderType = EColliderType::Collider2D;
	mColliderShape = EColliderShape::Pixel2D; // 변경된 이름 적용
}

CColliderPixel::CColliderPixel(const CColliderPixel& Prototype)
	: CColliderBase(Prototype)
{
	m_PixelTexture = Prototype.m_PixelTexture;
	m_BoundaryAABB = Prototype.m_BoundaryAABB;
	m_MapSize = Prototype.m_MapSize;
	m_CollisionColors = Prototype.m_CollisionColors;
	m_UseAlphaThreshold = Prototype.m_UseAlphaThreshold;
	m_MinAlpha = Prototype.m_MinAlpha;
}

CColliderPixel::~CColliderPixel() {}

void CColliderPixel::SetPixelMap(const std::string& TextureName)
{
	m_PixelTexture = CAssetManager::Get_Instance()->Get_TextureManger()->FindTexture(TextureName);
	if (m_PixelTexture)
	{
		const FTextureInfo* texInfo = m_PixelTexture->GetTexture(0);
		m_MapSize.x = static_cast<float>(texInfo->Width);
		m_MapSize.y = static_cast<float>(texInfo->Height);
		SetWorldScale(m_MapSize.x, m_MapSize.y, 1.f);
	}
}

void CColliderPixel::AddCollisionColor(const FPixelColor& Color)
{
	m_CollisionColors.push_back(Color);
}

void CColliderPixel::ClearCollisionColors()
{
	m_CollisionColors.clear();
}

void CColliderPixel::SetAlphaThreshold(unsigned char MinAlpha)
{
	m_UseAlphaThreshold = true;
	m_MinAlpha = MinAlpha;
}

//bool CColliderPixel::CheckPixelCollision(const FVector2D& WorldPos) const
//{
//	if (!m_PixelTexture) 
//		return false;
//	float LocalX = WorldPos.x - m_BoundaryAABB.Min.x;
//	float LocalY = m_BoundaryAABB.Max.y - WorldPos.y;
//
//	FPixelColor Pixel = m_PixelTexture->GetPixel(static_cast<int>(LocalX), static_cast<int>(LocalY));
//	for (const auto& color : m_CollisionColors) 
//	{ 
//		if (Pixel == color) 
//			return true; 
//	}
//
//	if (m_UseAlphaThreshold && Pixel.a >= m_MinAlpha) 
//	{ 
//		return true; 
//	}
//
//	return false;
//}

bool CColliderPixel::CheckPixelCollision(const FVector2D& WorldPos) const
{
	if (!m_PixelTexture)
		return false;

	// 1. AABB 범위 체크 (이건 월드 크기 기준이므로 정상 작동)
	if (WorldPos.x < m_BoundaryAABB.Min.x || WorldPos.x > m_BoundaryAABB.Max.x ||
		WorldPos.y < m_BoundaryAABB.Min.y || WorldPos.y > m_BoundaryAABB.Max.y)
	{
		return false;
	}

	// 2. 로컬 좌표 계산 (AABB의 좌상단 기준)
	float LocalX = WorldPos.x - m_BoundaryAABB.Min.x;
	float LocalY = m_BoundaryAABB.Max.y - WorldPos.y;

	// ==========================================================
	// ✅ 핵심 수정: 콜라이더 크기와 텍스처 크기의 비율 계산
	// ==========================================================

	// 현재 콜라이더의 월드 크기 (AABB 크기)
	float ColliderWidth = m_BoundaryAABB.Max.x - m_BoundaryAABB.Min.x;
	float ColliderHeight = m_BoundaryAABB.Max.y - m_BoundaryAABB.Min.y;

	// 텍스처의 실제 크기
	float TextureWidth = m_MapSize.x;
	float TextureHeight = m_MapSize.y;

	// 0으로 나누기 방지
	if (ColliderWidth <= 0.0f || ColliderHeight <= 0.0f) return false;

	// 비율을 적용하여 텍스처 좌표로 변환 (UV Mapping)
	// 예: 콜라이더가 200이고 클릭이 100이면(중간), 텍스처(100)에서도 50(중간)을 가져와야 함.
	int PixelX = static_cast<int>((LocalX / ColliderWidth) * TextureWidth);
	int PixelY = static_cast<int>((LocalY / ColliderHeight) * TextureHeight);

	// ==========================================================

	// 3. 경계 보정 (Clamp) - 부동소수점 오차 방지
	if (PixelX < 0) PixelX = 0;
	if (PixelY < 0) PixelY = 0;
	if (PixelX >= (int)TextureWidth) PixelX = (int)TextureWidth - 1;
	if (PixelY >= (int)TextureHeight) PixelY = (int)TextureHeight - 1;

	// 4. 픽셀 색상 가져오기
	FPixelColor Pixel = m_PixelTexture->GetPixel(PixelX, PixelY);

	// ... (이하 동일)
	for (const auto& color : m_CollisionColors)
	{
		if (Pixel == color)
			return true;
	}

	if (m_UseAlphaThreshold && Pixel.a >= m_MinAlpha)
	{
		return true;
	}

	return false;
}

BOOL CColliderPixel::Init()
{
	if (!__super::Init()) return FALSE;
	AddCollisionColor(FPixelColor(0, 0, 0, 255));
	return TRUE;
}


HRESULT CColliderPixel::Update(FLOAT DeltaTime)
{
	__super::Update(DeltaTime);

	float HalfWidth = 0.f;
	float HalfHeight = 0.f;

	// ✅ 플래그에 따라 크기 결정 방식 분기
	if (m_bUseWorldScaleBoundary)
	{
		// [옵션] 실제 월드 스케일 사용 (SetWorldScale 적용됨) - 구름용
		HalfWidth = m_WorldScale.x * 0.5f;
		HalfHeight = m_WorldScale.y * 0.5f;
	}
	else
	{
		// [기본] 텍스처 원본 크기 사용 (m_MapSize) - 튜토리얼 맵용
		HalfWidth = m_MapSize.x * 0.5f;
		HalfHeight = m_MapSize.y * 0.5f;
	}

	// AABB 계산 (공통 로직)
	m_BoundaryAABB.Min.x = m_WorldPostion.x - HalfWidth;
	m_BoundaryAABB.Min.y = m_WorldPostion.y - HalfHeight;
	m_BoundaryAABB.Max.x = m_WorldPostion.x + HalfWidth;
	m_BoundaryAABB.Max.y = m_WorldPostion.y + HalfHeight;

	mMin = { m_BoundaryAABB.Min.x, m_BoundaryAABB.Min.y, 0.f };
	mMax = { m_BoundaryAABB.Max.x, m_BoundaryAABB.Max.y, 0.f };

	return S_OK;
}

/// 기본 픽셀맵
//HRESULT CColliderPixel::Update(FLOAT DeltaTime)
//{
//	__super::Update(DeltaTime);
//	m_BoundaryAABB.Min.x = m_WorldPostion.x - m_MapSize.x * 0.5f;
//	m_BoundaryAABB.Min.y = m_WorldPostion.y - m_MapSize.y * 0.5f;
//	m_BoundaryAABB.Max.x = m_WorldPostion.x + m_MapSize.x * 0.5f;
//	m_BoundaryAABB.Max.y = m_WorldPostion.y + m_MapSize.y * 0.5f;
//	mMin = { m_BoundaryAABB.Min.x, m_BoundaryAABB.Min.y, 0.f };
//	mMax = { m_BoundaryAABB.Max.x, m_BoundaryAABB.Max.y, 0.f };
//	return S_OK;
//}


/// 구름용

//HRESULT CColliderPixel::Update(FLOAT DeltaTime)
//{
//	// 1. 부모 클래스 Update (여기서 m_WorldScale이 갱신됨)
//	__super::Update(DeltaTime);
//
//	// 2. 현재 월드 스케일(m_WorldScale)을 기준으로 AABB 계산
//	// - SetPixelMap만 호출한 경우: m_WorldScale == m_MapSize (자동 설정됨)
//	// - SetWorldScale로 덮어쓴 경우: m_WorldScale == 사용자 지정 크기
//	float HalfWidth = m_WorldScale.x * 0.5f;
//	float HalfHeight = m_WorldScale.y * 0.5f;
//
//	m_BoundaryAABB.Min.x = m_WorldPostion.x - HalfWidth;
//	m_BoundaryAABB.Min.y = m_WorldPostion.y - HalfHeight;
//	m_BoundaryAABB.Max.x = m_WorldPostion.x + HalfWidth;
//	m_BoundaryAABB.Max.y = m_WorldPostion.y + HalfHeight;
//
//	// 3. 충돌 매니저용 Min/Max 업데이트
//	mMin = { m_BoundaryAABB.Min.x, m_BoundaryAABB.Min.y, 0.f };
//	mMax = { m_BoundaryAABB.Max.x, m_BoundaryAABB.Max.y, 0.f };
//
//	return S_OK;
//}

CColliderPixel* CColliderPixel::Clone()
{
	return new CColliderPixel(*this);
}

bool CColliderPixel::Collision(FVector3D& HitPoint, CColliderBase* Dest)
{
	// 충돌체 타입에 따라 분기
	switch (Dest->GetColliderShape())
	{
	case EColliderShape::AABB2D:
	{
		return CCollision::CollisionPixelToAABB2D(HitPoint, this, (CColliderAABB2D*)Dest);

		break;
	}

	case EColliderShape::Sphere2D:
	{
		return CCollision::CollisionPixelToSphere2D(HitPoint, this, (CColliderSphere2D*)Dest);

		break;
	}
	case EColliderShape::OBB2D:
	{
		return CCollision::CollisionPixelToOBB2D(HitPoint, this, (CColliderOBB2D*)Dest);

		break;
	}
	case EColliderShape::Line2D:
	{
		return CCollision::CollisionPixelToLine2D(HitPoint, this, (CColliderLine2D*)Dest);

		break;
	}		
	}

	return false;
}

//Engine::FPixelColor Engine::CColliderPixel::GetPixelColor(const FVector2D& WorldPos) const
//{
//	// 픽셀 맵으로 사용할 텍스처가 없으면 기본 색상을 반환합니다.
//	if (!m_PixelTexture)
//	{
//		return Engine::FPixelColor();
//	}
//
//	// 월드 좌표를 텍스처의 로컬 좌표(좌상단 기준)로 변환합니다.
//	// 텍스처의 Y축은 아래로 갈수록 증가하므로 월드 좌표의 Y값을 반전시켜 계산합니다.
//	float LocalX = WorldPos.x - m_BoundaryAABB.Min.x;
//	float LocalY = m_BoundaryAABB.Max.y - WorldPos.y;
//
//	// 텍스처의 경계를 벗어나는지 확인합니다.
//	if (LocalX < 0 || LocalX >= m_MapSize.x || LocalY < 0 || LocalY >= m_MapSize.y)
//	{
//		return Engine::FPixelColor(); // 경계 밖이면 기본 색상 반환
//	}
//
//	// CTexture 클래스의 GetPixel 함수를 호출하여 해당 좌표의 픽셀 색상을 가져옵니다.
//	return m_PixelTexture->GetPixel(static_cast<int>(LocalX), static_cast<int>(LocalY));
//}

Engine::FPixelColor Engine::CColliderPixel::GetPixelColor(const FVector2D& WorldPos) const
{
	if (!m_PixelTexture) return Engine::FPixelColor();

	// 1. 로컬 좌표
	float LocalX = WorldPos.x - m_BoundaryAABB.Min.x;
	float LocalY = m_BoundaryAABB.Max.y - WorldPos.y;

	// 2. 비율 계산 (Scale 대응)
	float ColliderWidth = m_BoundaryAABB.Max.x - m_BoundaryAABB.Min.x;
	float ColliderHeight = m_BoundaryAABB.Max.y - m_BoundaryAABB.Min.y;

	if (ColliderWidth <= 0.0f || ColliderHeight <= 0.0f) return Engine::FPixelColor();

	int PixelX = static_cast<int>((LocalX / ColliderWidth) * m_MapSize.x);
	int PixelY = static_cast<int>((LocalY / ColliderHeight) * m_MapSize.y);

	// 3. Clamp
	int TexWidth = (int)m_MapSize.x;
	int TexHeight = (int)m_MapSize.y;

	if (PixelX < 0) PixelX = 0;
	if (PixelY < 0) PixelY = 0;
	if (PixelX >= TexWidth) PixelX = TexWidth - 1;
	if (PixelY >= TexHeight) PixelY = TexHeight - 1;

	return m_PixelTexture->GetPixel(PixelX, PixelY);
}
