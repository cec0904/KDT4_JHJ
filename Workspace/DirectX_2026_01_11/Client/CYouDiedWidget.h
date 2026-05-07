#pragma once
#include <Engine/CSceneUIObject.h>

BEGIN(Engine)
class CSpriteComponent;
class CAnimation2D;
END

BEGIN(Client)
class CYouDiedWidget : public CSceneObject
{
	friend class CScene;

public:
	CYouDiedWidget();
	CYouDiedWidget(const CYouDiedWidget& Prototype);
	CYouDiedWidget(CYouDiedWidget&& Prototype) noexcept;
	virtual ~CYouDiedWidget();

	// 컴포넌트
protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	CAnimation2D* mAnimation = nullptr;

	// 정보
protected:
	bool bIsOnceActive = false;
	float mOpcity = 1.0f;

public:
	void SetOnceActive(const bool& _Active);
	const bool& GetOnceActive();

	
protected:
	

	// 시점 함수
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

	virtual CYouDiedWidget* Clone();

	// Imgui Render
public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	


};
END