#pragma once
#pragma once
#include <Engine/CSceneObject.h>
#include "CBulletObject.h"
#include <Engine/CCameraManager.h>



BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CMovementComponent;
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

#pragma region MoveComponent
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
#pragma endregion MoveComponent

#pragma region RotationComponent
	Engine::CSharedPtr<Engine::CRotationComponent> mRotation;
#pragma endregion RotationComponent

#pragma region Target
	Engine::CSharedPtr<Engine::CSceneObject> mTarget;
	Engine::CSharedPtr<Engine::CSceneObject> mGrivityTarget;
	Engine::CSharedPtr<Engine::CSceneObject> mElif_KnockBackTarget;
	Engine::CSharedPtr<Engine::CSceneObject> mGoblin_KnockBackTarget;
#pragma endregion
	float mFireTime = 1.f;
	int mFireCount = 0;
	BOOL mbIsAttack = FALSE;
	float mAngle = FALSE;

public:
	BOOL GetIsAttack()
	{
		return mbIsAttack;
	}
public:
	void SetTarget(CSceneObject* Target)
	{
		mTarget = Target;
	}

	void SetGrvitiyTarget(CSceneObject* Target)
	{
		mGrivityTarget = Target;
	}

	void SetGoblinKnockBackTarget(CSceneObject* Target)
	{
		mGoblin_KnockBackTarget = Target;
	}

	void SetElifKnockBackTarget(CSceneObject* Target)
	{

		mElif_KnockBackTarget = Target;
	}

public:
	BOOL Init() override;
	HRESULT Update(float DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

};
END

