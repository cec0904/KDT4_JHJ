#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CSpriteComponent;
END

class CMDHR_Logo : public CSceneObject
{
	friend class CScene;

protected:
	CMDHR_Logo();
	CMDHR_Logo(const CMDHR_Logo& Prototype);
	CMDHR_Logo(CMDHR_Logo&& Prototype) noexcept;
	virtual ~CMDHR_Logo();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	class CAnimation2D* mAnimation;

	bool m_bStartFadeOut = false;

public:
	virtual BOOL Init() override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;

public:
	bool IsAnimationEnd();
	bool SetOpacity(float Opacity);

private:
	void DeathCheck();


public:
	bool Soundbool = false;
	bool MDHR_Logo_SoundOn(const bool& _SoundOn);
	bool Title_SoundOn(const bool& _SoundOn);
	
};

