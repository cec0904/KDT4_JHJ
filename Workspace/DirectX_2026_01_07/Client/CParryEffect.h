#pragma once
#include "CBaseEffect.h"

BEGIN(Client)
class CParryEffect : public CBaseEffect
{
public:
	CParryEffect();
	CParryEffect(const CParryEffect& Obj);
	CParryEffect(CParryEffect&& Obj);
	virtual ~CParryEffect();

public:
	Engine::CSharedPtr<class CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<class CColliderSphere2D> mBody;
	Engine::CSharedPtr<class CAudioComponent> mAudio;
	class CAnimation2D* mAnimation;

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};
END

