#pragma once
#include "CBaseEffect.h"

namespace Move::Dust
{
	enum Type
	{
		A,
		B,
		C
	};
}

BEGIN(Client)
class CMoveDust : public CBaseEffect
{
public:
	CMoveDust();
	CMoveDust(const CMoveDust& _Effect);
	CMoveDust(CMoveDust&& _Effect);
	virtual ~CMoveDust();

protected:
	Engine::CSharedPtr<class CSpriteComponent> mRenderPtr;
	Engine::CSharedPtr<class CColliderSphere2D> mBody;
	Engine::CSharedPtr<class CAudioComponent> mAudio;
	class CAnimation2D* mAnimation;

	Move::Dust::Type mType = Move::Dust::A;

public:
	void SetStartPostion(const Engine::FVector3D& PlayerPos)
	{
		this->SetRelativePos(PlayerPos);
	}

	void SetDustType(Move::Dust::Type _Type);
	void SetFlip(bool bFlip);

public:

	BOOL Init() override;
	HRESULT Update(FLOAT DeltaTime) override;
	HRESULT Render(FLOAT DeltaTime) override;

	void DeathCheck();
};
END

