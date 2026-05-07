#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Engine)
class CAnimation2D;
class CSpriteComponent;
class CColliderBase;
class CColliderSphere2D;
class CColliderOBB2D;
class CAnimation2D;
class CAudioComponent;
END

BEGIN(Client)
class CTheRootPack;
END

BEGIN(Client)
class CFarm : public CSceneObject
{
	friend class CScene;

public:
	CFarm();
	CFarm(const CFarm& Prototype);
	CFarm(CFarm&& Prototype) noexcept;
	virtual ~CFarm();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mColliderBody;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mActiveBody;

	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;


protected:
	CAnimation2D* mAnimation = nullptr;


public:
	bool mbIsPopUpActive = false;
	bool mbWillCheageScene = false;

private:
	// 키 UP 대기 플래그
	bool mbWaitForKeyUp = false;

public:
	// Getter
	const bool& GetIsPopUpActive() const
	{
		return mbIsPopUpActive;
	}

	/// <summary>
	/// 팝업의 활성 상태를 설정.
	/// </summary>
	/// <param name="_Active">팝업을 활성화하려면 true, 비활성화하려면 false</param>
	void SetIsPopUpActive(const bool& _Active);

	const bool& GetWillChangeScene()
	{
		return mbWillCheageScene;
	}

	void SetWillChangeScene(const bool& _Active)
	{
		mbWillCheageScene = _Active;
	}

public:
	// Getter
	const bool& GetIsKeyInputActive() const
	{
		return CFarmKeyInputActive;
	}

	// Setter
	void SetIsKeyInputActive(const bool& _Active)
	{
		CFarmKeyInputActive = _Active;
	}

protected:
	bool CFarmKeyInputActive = false;

protected:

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

	virtual CFarm* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	// 충돌 바인드
protected:
	void FarmActiveBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void FarmActiveBodyCollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void FarmeActiveBodyCollisionEnd(Engine::CColliderBase* Dest);
};
END