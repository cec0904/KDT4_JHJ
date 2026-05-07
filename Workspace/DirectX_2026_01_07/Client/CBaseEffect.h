#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CBaseEffect : public CSceneObject
{
	friend class CScene;

protected:
	CSharedPtr<Engine::CSpriteComponent> mRoot;
	CSharedPtr<Engine::CAudioComponent> mAudio;

	CAnimation2D* mAnimation = nullptr;

	bool mLoop = false;

protected:
	CBaseEffect();
	CBaseEffect(const CBaseEffect& Obj);
	CBaseEffect(CBaseEffect&& Obj);
	virtual ~CBaseEffect();


public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	virtual void SetAnimationRotation(CONST float& angle) {}
public:
	virtual void AnimationEnd();

public:
	virtual void SetAnimation(const std::string& Name,
		float PlayTime = 1.f,
		float PlayRate = 1.f,
		bool Loop = false,
		bool Reverse = false);
};
END