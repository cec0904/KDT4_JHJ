#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CTargetExplosion : public CBaseEffect
{
protected:
	Engine::CSharedPtr<CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<CAudioComponent> mAudio;
	Engine::CAnimation2D* mAnimation;

public:
	CTargetExplosion();
	CTargetExplosion(const CTargetExplosion& Obj);
	CTargetExplosion(CTargetExplosion&& Obj);
	virtual ~CTargetExplosion();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};
END

