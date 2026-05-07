#pragma once
#include "CBaseEffect.h"

BEGIN(Client)
class CPeashot_Ex_DeathEffect : public CBaseEffect
{
public:
	CPeashot_Ex_DeathEffect();
	CPeashot_Ex_DeathEffect(const CPeashot_Ex_DeathEffect& Obj);
	CPeashot_Ex_DeathEffect(CPeashot_Ex_DeathEffect&& Obj);
	virtual ~CPeashot_Ex_DeathEffect();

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