#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CBossExplosion : public CBaseEffect
{
protected:
	Engine::CSharedPtr<CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<CAudioComponent> mAudio;
	CAnimation2D* mAnimation;

public:
	CBossExplosion();
	CBossExplosion(const CBossExplosion& Obj);
	CBossExplosion(CBossExplosion&& Obj);
	virtual ~CBossExplosion();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};
END

