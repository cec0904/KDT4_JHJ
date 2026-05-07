#pragma once
#include <Engine/CGameEngineCooldownTimer.h>
#include <Engine/CSceneObject.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CStaticMeshComponent;
class CMovementComponent;
class CColliderBase;
class CColliderAABB2D;
class CColliderOBB2D;
class CSpriteComponent;
class CAnimation2D;
END

BEGIN(Client)
class CSpread : public CSceneObject
{
	friend class CScene;

protected:
	CAnimation2D* mAnimation = nullptr;
	Engine::CSharedPtr<Engine::CSpriteComponent> mRoot;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

protected:
	CSpread();
	CSpread(const CSpread& Prototype);
	CSpread(CSpread&& Prototype) noexcept;
	virtual ~CSpread();

private:
	float mSpeed = 1300.0f;
	FVector3D mDirection = FVector3D(1.0f, 0.0f, 0.0f);
	float mAngle = 0.0f; // 발사 각도 저장

	const float fWidth = 350.0f;
	const float fHeight = 350.f;
	Engine::CGameEngineCooldownTimer mLifeTimer;

public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	Engine::CColliderOBB2D* GetBody()
	{
		return mBody;
	}

public:
	void SetBulletSpeed(const float& Speed)
	{
		mSpeed = Speed;
	}

	//(스프라이트도 함께 회전)
	// 각도로 방향 설정 
	void SetBulletDirection(float angleInDegrees);
	// 벡터로 직접 방향 설정
	void SetBulletDirection(const FVector3D& dir);

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;

private:
	void CollisionSpread(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CreateSpreadDeathEffect(const FVector3D& HitPoint);
	void CreateSpreadHitEffect(const FVector3D& HitPoint);
};
END

