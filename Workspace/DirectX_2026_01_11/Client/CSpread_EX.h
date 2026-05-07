#pragma once
BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CStaticMeshComponent;
class CMovementComponent;
class CColliderBase;
class CColliderAABB2D;
class CColliderOBB2D;
class CColliderSphere2D;
class CSpriteComponent;
class CAnimation2D;
END

BEGIN(Client)
class CSpread_EX : public Engine::CSceneObject
{
	friend class CScene;

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mFlame;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;

protected:
	Engine::CAnimation2D* mAnimation = nullptr;
	Engine::CAnimation2D* mSubAnimation = nullptr;
protected:
	CSpread_EX();
	CSpread_EX(const CSpread_EX& Prototype);
	CSpread_EX(CSpread_EX&& Prototype) noexcept;
	virtual ~CSpread_EX();

private:
	float mSpeed = CCupHeadGameDataBase::DataAcess.mPeashooter_EX_Speed;
	FVector3D mDirection = FVector3D(1.0f, 0.0f, 0.0f);
	float mAngle = 0.0f; // 발사 각도 저장

	const float mfWidth = 512.0f;
	const float mfHeight = 512.f;
	const float mfLifeTime = 5.0f;

public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	Engine::CColliderSphere2D* GetBody()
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
	void SetBasicBulletCollisionProfile(const std::string& Name);

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;

	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime)override;
	virtual HRESULT Collision(FLOAT DeltaTime)override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CSpread_EX* Clone();

	virtual void EndFrame(FLOAT DeltaTime) override;

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
private:
	void CollisionCSpread_EX_Begin(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCSpread_EX_Overlap(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCSpread_EX_End(class CColliderBase* Dest);

public:
	void CreateSpread_EX_DeathEffect(const FVector3D& HitPoint);

public:
	void Spread_Ex_Spawn_Animation_End();
};
END