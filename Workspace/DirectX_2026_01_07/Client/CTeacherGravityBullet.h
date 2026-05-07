#pragma once
#include <Engine/CSceneObject.h>


BEGIN(Engine)
class CStaticMeshComponent;
class CMovementComponent;
class CColliderSphere2D;
END

BEGIN(Client)
enum class EGravityType : INT
{
	NONE = -1,
	PULL,
	PUSH,
	End
};

class CTeacherGravityBullet : public CSceneObject
{
	friend class CScene;
	
protected:
	CTeacherGravityBullet();
	CTeacherGravityBullet(const CTeacherGravityBullet& Prototype);
	CTeacherGravityBullet(CTeacherGravityBullet&& Prototype) noexcept;
	virtual ~CTeacherGravityBullet();

protected:
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;

protected:
	EGravityType mGravityType = EGravityType::PULL;
	float mSpeed = 200.f;
	float mDistance = 150.f;
	float mDuration = 1.f;
	float mRange = 500.f;
	float mGravitySpeed = 400.f;

public:
	float GetBulletSpeed() const
	{
		return mSpeed;
	}

	void SetBulletSpeed(const float& Speed)
	{
		mSpeed = Speed;
	}

	EGravityType GetGravityType()
	{
		return mGravityType;
	}

	void SetGravityType(EGravityType Type)
	{
		mGravityType = Type;
	}

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
};

END
