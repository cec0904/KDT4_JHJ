#pragma once
#include "CBaseEffect.h"

BEGIN(Client)

class CDashDust : public CBaseEffect
{
protected:
	Engine::CSharedPtr<class CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<class CColliderSphere2D> mBody;
	Engine::CSharedPtr<class CAudioComponent> mAudio;
	class CAnimation2D* mAnimation;

public:
	CDashDust();
	CDashDust(const CDashDust& Obj);
	CDashDust(CDashDust&& Obj);
	virtual ~CDashDust();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};

END

