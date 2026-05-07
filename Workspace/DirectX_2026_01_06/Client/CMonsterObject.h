#pragma once
#pragma once
#include <Engine/CSceneObject.h>

#include "CBulletObject.h"


BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CMovementComponent;
class CColliderBase;
class CColliderAABB2D;
class CColliderSphere2D;
class CColliderOBB2D;
class CRotationComponent;
class CSpriteComponent;
class CWidgetComponent;
END

BEGIN(Engine)
enum class EMonsterState
{
	Idle,
	Recone,
	Research,
	Move,
	Attack,
	End
};
END

BEGIN(Client)
class CBulletObject;
enum eBLADESTATUS;
END

BEGIN(Client)
class CMonsterObject : public CSceneObject
{
	friend class CScene;

protected:
	CMonsterObject();
	CMonsterObject(const CMonsterObject& Prototype);
	CMonsterObject(CMonsterObject&& Prototype) noexcept;
	virtual ~CMonsterObject();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mRoot;
	//Engine::CSharedPtr<Engine::CColliderAABB2D> mBody;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;
	//Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

#pragma region MoveComponent
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
#pragma endregion MoveComponent

#pragma region RotationComponent
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;
#pragma endregion RotationComponent

#pragma region Target
	Engine::CSharedPtr<Engine::CSceneObject> mTarget;
#pragma endregion

	//Widget Component
	CSharedPtr<Engine::CWidgetComponent> mWidgetCoponent;

	EMonsterState mState;

	float mDetectDistance = 0.f;

	float mDamageDuration = 1.0f;

	//몬스터 체력 
	int mHP = 5;

private:
	void CollisionMonster(const FVector3D& HitPont, class CColliderBase* Dest);
	void CollisionMonsterEnd(CColliderBase* Dest);
	void CollisionMonsterOverlap(const FVector3D& HitPont, class CColliderBase* Dest);

public:
	virtual float Damage(float Attack, CSceneObject* Obj);

public:
	EMonsterState GetState() const
	{
		return mState;
	}

	void SetState(EMonsterState State)
	{
		mState = State;
	}

	void SetTarget(CSceneObject* Target)
	{
		mTarget = Target;
	}

	void SetSubDamage(const int& Damage)
	{
		mHP -= Damage;
	}

protected:
protected:
	virtual void Idle(float DeltaTime);
	virtual void Recone(float DeltaTime);
	virtual void Research(float DeltaTime);
	virtual void Move(float DeltaTime);
	virtual void Attack(float DeltaTime);

public:
	BOOL Init() override;
	HRESULT Update(float DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

};
END

