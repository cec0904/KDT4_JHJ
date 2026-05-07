#pragma once
#include <Engine/CSceneObject.h>

// 1309.85 799.10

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
class CTheRootPack_Dragon;
END

BEGIN(Client)
class CDragonTower : public CSceneObject
{
	friend class CScene;

public:
	CDragonTower();
	CDragonTower(const CDragonTower& Prototype);
	CDragonTower(CDragonTower&& Prototype) noexcept;
	virtual ~CDragonTower();

protected:
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mColliderBody;
	Engine::CSharedPtr<Engine::CColliderSphere2D> mActiveBody;

	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

protected:
	Engine::CAnimation2D* mAnimation = nullptr;


public:
	bool mbIsPopUpActive = false;
	bool mbWillCheageScene = false;

private:
	// 키 뗌 대기 플래그
	bool mbWaitForKeyUp = false;

public:
	// Getter
	const bool& GetIsPopUpActive() const
	{
		return mbIsPopUpActive;
	}

	/// <summary>
	/// 팝업 활성화 상태를 설정.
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

	virtual CDragonTower* Clone();

public:
	virtual HRESULT SceneDebugRender(FLOAT DeltaTime) override;

	// 충돌 바인드
protected:
	void DragonTowerActiveBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void DragonTowerActiveBodyCollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void DragonTowerActiveBodyCollisionEnd(Engine::CColliderBase* Dest);
};
END