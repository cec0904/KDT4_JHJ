#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSceneComponent;
END

BEGIN(Client)

class CPeashotSparkEffect : public CBaseEffect
{
protected:
	Engine::CSceneComponent* m_FollowTarget = nullptr;
	FVector2D m_LocalOffset = FVector2D(0, 0);
	bool m_bIsPooled = false;

public:
	CPeashotSparkEffect();
	CPeashotSparkEffect(const CPeashotSparkEffect& Obj);
	CPeashotSparkEffect(CPeashotSparkEffect&& Obj);
	virtual ~CPeashotSparkEffect();

public:
	void SetFollowTarget(Engine::CSceneComponent* target, float offsetX, float offsetY);
	void StopFollowing();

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