#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>


BEGIN(Engine)
template<typename T>
class CSharedPtr;
class CStaticMeshComponent;
class CSpriteComponent;
class CCameraComponent;
class CColliderBase;
class CColliderAABB2D;
class CColliderPixel;
class CAnimation2D;
class CAudioComponent;
END


BEGIN(Client)
class CTarget : public CSceneObject
{
	friend class CScene;

protected:
	CTarget();
	CTarget(const CTarget& Prototype);
	CTarget(CTarget&& Prototype) noexcept;
	virtual ~CTarget();

	// 밑둥
protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mStandSpriteRenderPtr;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mStandBodyRenderPtr;

	// 과녁
protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mTargetSpriteRenderPtr;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mTargetBodyRenderPtr;

	Engine::CAnimation2D* mAnimation = nullptr;

	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	// 투명도
	float mOpcity = 1.0f;
	// 사이즈(너비)
	FLOAT fStandfWidth = 0.0f;
	// 사이즈(높이)
	FLOAT fStandHeight = 0.0f;

	FLOAT fTargetfWidth = 0.0f;
	FLOAT fTargetfHeight = 0.0f;

	UINT mHp = 20;

	Engine::CGameEngineCooldownTimer mColorTime;


public:
	// Getter
	FLOAT GetStandWidth()
	{
		return fStandfWidth;
	}

	// Getter
	FLOAT GetStandHeight()
	{
		return fStandHeight;
	}

	// Getter
	FLOAT GetTargetWidth()
	{
		return fTargetfWidth;
	}

	// Getter
	FLOAT GetTargetHeight()
	{
		return fTargetfHeight;
	}

public:
	void SetMinusHp(UINT _Damage)
	{
		this->mHp -= _Damage;
	}

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
public:

	void CreateBossExplosion();

private:
	void CollisionCTargetBegin(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCTargetOverLap(const FVector3D& HitPoint, class CColliderBase* Dest);
	void CollisionCTargetEnd(class CColliderBase* Dest);


public:
	void DeathSoundOn(const bool& _SoundOn);
};
END

