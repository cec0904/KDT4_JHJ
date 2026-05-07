#pragma once
#include "CBaseEffect.h"

BEGIN(Client)
class CSpread_Ex_DeathEffect : public CBaseEffect
{
public:
	CSpread_Ex_DeathEffect();
	CSpread_Ex_DeathEffect(const CSpread_Ex_DeathEffect& Obj);
	CSpread_Ex_DeathEffect(CSpread_Ex_DeathEffect&& Obj);
	virtual ~CSpread_Ex_DeathEffect();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

	virtual void AnimationEnd() override;

	virtual void SetAnimation(const std::string& Name,
		float PlayTime = 1.f,
		float PlayRate = 1.f,
		bool Loop = false,
		bool Reverse = false) override;
};
END