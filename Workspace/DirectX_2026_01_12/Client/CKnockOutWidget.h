#pragma once
#include <Engine/CSceneUIObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
END

BEGIN(Client)
class CKnockOutWidget : public CSceneUIObject
{
	friend class CScene;

protected:
	CKnockOutWidget();
	CKnockOutWidget(const CKnockOutWidget& Prototype);
	CKnockOutWidget(CKnockOutWidget&& Prototype) noexcept;
	virtual ~CKnockOutWidget();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	CAnimation2D* mAnimation;

protected:
	bool bIsOnceActive = false;

	void	SetOnceActive(const bool& _Active)
	{
		bIsOnceActive = _Active;
	}

	const bool& GetOnceActive()
	{
		return bIsOnceActive;
	}



protected:
	float mOpcity = 1.0f;

public:
	virtual BOOL Init() override;
	virtual BOOL Init(const char* FileName) override;
	virtual HRESULT PreUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Update(FLOAT DeltaTime) override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime) override;
	virtual HRESULT Collision(FLOAT DeltaTime) override;
	virtual HRESULT PreRender(FLOAT DeltaTime) override;
	virtual HRESULT Render(FLOAT DeltaTime) override;
	virtual HRESULT PostRender(FLOAT DeltaTime) override;

	virtual CKnockOutWidget* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;
};
END

