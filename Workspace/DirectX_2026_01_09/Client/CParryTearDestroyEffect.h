#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CParryTearDestroyEffect : public CBaseEffect
{
protected:
	Engine::CSharedPtr<class CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<class CAudioComponent> mAudio;
	class CAnimation2D* mAnimation;

public:
	CParryTearDestroyEffect();
	CParryTearDestroyEffect(const CParryTearDestroyEffect& Obj);
	CParryTearDestroyEffect(CParryTearDestroyEffect&& Obj);
	virtual ~CParryTearDestroyEffect();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};
END
