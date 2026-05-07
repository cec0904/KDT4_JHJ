#pragma once
#include "CBaseEffect.h"

class COverWorldMoveDust : public CBaseEffect
{
protected:
	Engine::CSharedPtr<class CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<class CColliderSphere2D> mBody;
	Engine::CSharedPtr<class CAudioComponent> mAudio;
	class CAnimation2D* mAnimation;

public:
	COverWorldMoveDust();
	COverWorldMoveDust(const COverWorldMoveDust& Obj);
	COverWorldMoveDust(COverWorldMoveDust&& Obj);
	virtual ~COverWorldMoveDust();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};