#pragma once
#include "CColliderBase.h"
#include <vector>

BEGIN(Engine)
struct	FPixelColor;
class	CTexture;
END

BEGIN(Engine)

class CColliderPixel : public CColliderBase
{
	friend class CScene;
	friend class CSceneObject;

protected:
	CColliderPixel();
	CColliderPixel(const CColliderPixel& Prototype);
	virtual ~CColliderPixel();

protected:
	CSharedPtr<CTexture> m_PixelTexture;
	FAABB2D m_BoundaryAABB = {};
	FVector2D m_MapSize = {};

	std::vector<FPixelColor> m_CollisionColors;
	bool m_UseAlphaThreshold = false;
	unsigned char m_MinAlpha = 1;

	// 월드 스케일 사용 여부
	bool m_bUseWorldScaleBoundary = false;

public:
	void SetUseWorldScaleBoundary(bool _Enable = false) 
	{ 
		m_bUseWorldScaleBoundary = _Enable; 
	}

	/// <summary>
	/// 텍스처 이름을 사용하여 픽셀 맵을 설정
	/// </summary>
	/// <param name="TextureName">설정할 텍스처의 이름.</param>
	void SetPixelMap(const std::string& TextureName);

	/// <summary>
	/// 충돌 색상을 추가
	/// </summary>
	/// <param name="Color">추가할 픽셀 색상.</param>
	void AddCollisionColor(const FPixelColor& Color);

	/// <summary>
	/// 충돌 색상을 조건들을 지웁니다.
	/// </summary>
	void ClearCollisionColors();

	/// <summary>
	/// 알파 임계값을 설정.
	/// </summary>
	/// <param name="MinAlpha">설정할 최소 알파 값</param>
	void SetAlphaThreshold(unsigned char MinAlpha);

	bool CheckPixelCollision(const FVector2D& WorldPos) const;
	const FAABB2D& GetBoundaryAABB() const { return m_BoundaryAABB; }

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual CColliderPixel* Clone() override;
	virtual bool Collision(FVector3D& HitPoint, CColliderBase* Dest) override;

	// 픽셀 색상을 가져오는 함수를 재정의
	virtual Engine::FPixelColor GetPixelColor(const FVector2D& WorldPos) const override;
};
END