#pragma once
#pragma once
#include <Engine/CSceneObject.h>

#include "CBulletObject.h"


BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CMovementComponent;
class CColliderAABB2D;
class CColliderSphere2D;
class CRotationComponent;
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
	Engine::CSharedPtr<Engine::CStaticMeshComponent> mRoot;
	Engine::CSharedPtr<Engine::CColliderAABB2D> mBody;
	// Engine::CSharedPtr<Engine::CColliderSphere2D> mBody;

#pragma region MoveComponent
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
#pragma endregion MoveComponent

#pragma region RotationComponent
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;
#pragma endregion RotationComponent

#pragma region Target
	Engine::CSharedPtr<Engine::CSceneObject> mTarget;
#pragma endregion
	float mDetectDistance = 0.f;

	//몬스터 체력 
	int mHP = 5;

private:
	void CollisionMonster(const FVector3D& HitPont, class CColliderBase* Dest);

public:
	virtual float Damage(float Attack, CSceneObject* Obj);


public:
	void SetTarget(CSceneObject* Target)
	{
		mTarget = Target;
	}
public:
	BOOL Init() override;
	HRESULT Update(float DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;





};
END

