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
class CMonster : public CSceneObject
{
	friend class CScene;

protected:
	CMonster();
	CMonster(const CMonster& Prototype);
	CMonster(CMonster&& Prototype) noexcept;
	virtual ~CMonster();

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
#pragma endregion
	float mFireTime = 1.f;


public:
	void SetTarget(CSceneObject* Target)
	{
		mTarget = Target;
	}

public:
	BOOL Init() override;
	HRESULT Update(float DeltaTime) override;

};
END

