#pragma once
#include "CBaseEffect.h"

BEGIN(Client)
class CMeteoDustEffect : public CBaseEffect
{
public:
	CMeteoDustEffect();
	CMeteoDustEffect(const CMeteoDustEffect& Obj);
	CMeteoDustEffect(CMeteoDustEffect&& Obj);
	virtual ~CMeteoDustEffect();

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

