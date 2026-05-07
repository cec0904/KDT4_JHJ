#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CColliderSphere2D;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CCharge_Up_EX : public CBaseEffect
{
protected:
	Engine::CSharedPtr<CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<CColliderSphere2D> mBody;
	Engine::CSharedPtr<CAudioComponent> mAudio;
protected:
	CAnimation2D* mAnimation = nullptr;

public:
	CCharge_Up_EX();
	CCharge_Up_EX(const CCharge_Up_EX& Obj);
	CCharge_Up_EX(CCharge_Up_EX&& Obj);
	virtual ~CCharge_Up_EX();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};
END