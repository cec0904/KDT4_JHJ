#pragma once
#include "CBaseEffect.h"

BEGIN(Engine)
class CSpriteComponent;
class CColliderSphere2D;
class CAudioComponent;
class CAnimation2D;
END

BEGIN(Client)
class CCryLoopEffect : public CBaseEffect
{
protected:
	Engine::CSharedPtr<CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<CColliderSphere2D> mBody;
	Engine::CSharedPtr<CAudioComponent> mAudio;
protected:
	CAnimation2D* mAnimation = nullptr;
	bool mbIsStopping = false; // End 애니메이션 진행 중인지 플래그

public:
	CCryLoopEffect();
	CCryLoopEffect(const CCryLoopEffect& Obj);
	CCryLoopEffect(CCryLoopEffect&& Obj);
	virtual ~CCryLoopEffect();

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(float DeltaTime) override;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos);
	void SetFlip(bool bFlip);

	// 외부(보스)에서 호출: 울음을 멈추고 종료 애니메이션 재생
	void StopLoopEffect();

private:
	// Notify 콜백: Start 애니메이션의 마지막 프레임에서 호출됨
	void OnStartAnimLastFrame();

	// SetEndFunction 콜백: End 애니메이션이 끝나면 호출됨
	void OnEndAnimFinished();
};

END