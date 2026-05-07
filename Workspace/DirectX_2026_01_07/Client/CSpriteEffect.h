#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CSpriteEffect : public CSceneObject
{
	friend class CScene;

protected:
	CSharedPtr<Engine::CSpriteComponent> mRoot;
	CSharedPtr<Engine::CAudioComponent> mAudio;

	CAnimation2D* mAnimation = nullptr;

	bool mLoop = false;

protected:
	CSpriteEffect();
	CSpriteEffect(const CSpriteEffect& Obj);
	CSpriteEffect(CSpriteEffect&& Obj);
	virtual ~CSpriteEffect();


public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

private:
	virtual void AnimationEnd();

public:
	virtual void SetAnimation(const std::string& Name,
		float PlayTime = 1.f, 
		float PlayRate = 1.f, 
		bool Loop = false, 
		bool Reverse = false);
};
END