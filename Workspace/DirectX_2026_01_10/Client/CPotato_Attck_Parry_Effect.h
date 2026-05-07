#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CColliderSphere2D;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CPotato_Attck_Parry_Effect : public CBaseEffect
{
protected:
	Engine::CSharedPtr<CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<CColliderSphere2D> mBody;
	Engine::CSharedPtr<CAudioComponent> mAudio;
	CAnimation2D* mAnimation;

public:
	CPotato_Attck_Parry_Effect();
	CPotato_Attck_Parry_Effect(const CPotato_Attck_Parry_Effect& Obj);
	CPotato_Attck_Parry_Effect(CPotato_Attck_Parry_Effect&& Obj);
	virtual ~CPotato_Attck_Parry_Effect();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);

	void SetFlip(bool bFlip);
	void DeathCheck();
};
END