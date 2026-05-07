#pragma once
#include "CBaseEffect.h"

BEGIN(Client)
class CSpreadDeathEffect : public CBaseEffect
{
public:
	CSpreadDeathEffect();
	CSpreadDeathEffect(const CSpreadDeathEffect& Obj);
	CSpreadDeathEffect(CSpreadDeathEffect&& Obj);
	virtual ~CSpreadDeathEffect();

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

