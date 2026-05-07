#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CColliderSphere2D;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CDust_Ex : public CBaseEffect
{
public:
	CDust_Ex();
	CDust_Ex(const CDust_Ex& _Effect);
	CDust_Ex(CDust_Ex&& _Effect);
	virtual ~CDust_Ex();

protected:
	Engine::CSharedPtr<CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<CColliderSphere2D> mBody;
	Engine::CSharedPtr<CAudioComponent> mAudio;
	Engine::CAnimation2D* mAnimation;

public:
	virtual void SetAnimationRotation(CONST float& angle) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);
	void SetFlip(bool bFlip);

public:

	BOOL Init() override;
	HRESULT Update(FLOAT DeltaTime) override;
	HRESULT Render(FLOAT DeltaTime) override;

	void DeathCheck();
};
END