#pragma once
#include <Engine/CSceneObject.h>

BEGIN(Client)
enum class EOverWorldCupHeadState
{
	NONE,
	DOWN_IDLE,
	DOWN_MOVE,
	UP_IDEL,
	UP_MOVE,
	SIDE_IDLE,
	SIDE_MOVE,
	DU_IDLE,
	DU_MOVE,
	DD_MOVE,
	DD_IDLE,
	MAX
};
END

BEGIN(Engine)
class CAnimation2D;
class CColliderBase;
END

BEGIN(Client)
class CZButtonWidget;
END

BEGIN(Client)
class CCupHead_OverWorld_Player : public CSceneObject
{
// 생성자 및 소멸자
public:
	CCupHead_OverWorld_Player();
	CCupHead_OverWorld_Player(const CCupHead_OverWorld_Player& Prototype);
	CCupHead_OverWorld_Player(CCupHead_OverWorld_Player&& Prototype) noexcept;
	virtual ~CCupHead_OverWorld_Player();

// 컴포넌트 
protected:
	CAnimation2D* mAnimation = nullptr;
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

	// 센서
protected:
	CSharedPtr<Engine::CColliderOBB2D> m_TopSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_BottomSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_LeftSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_RightSensor;
	BOOL m_bIsBlockedUp = FALSE;
	BOOL m_bIsBlockedDown = FALSE;
	BOOL m_bIsBlockedLeft = FALSE;
	BOOL m_bIsBlockedRight = FALSE;
	FLOAT m_Opacity = 1.0f;

	// 위젯
protected:
	CSharedPtr<Engine::CSpriteComponent> mZButton;
	
public:
	// 충돌 콜백 함수
	void OnTopSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnTopSensorCollisionEnd(Engine::CColliderBase* Dest);
	void OnBottomSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnBottomSensorCollisionEnd(Engine::CColliderBase* Dest);
	void OnLeftSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnLeftSensorCollisionEnd(Engine::CColliderBase* Dest);
	void OnRightSensorCollision(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void OnRightSensorCollisionEnd(Engine::CColliderBase* Dest);

	void PlayerBodyCollisionBegin(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void PlayerBodyCollisionOverLap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void PlayerBodyCollisionEnd(Engine::CColliderBase* Dest);

	// 상태 값
protected:
	bool mbIsDown_Idle	= false;
	bool mbIsUp_Idle	= false;
	bool mbIsSide_Idle	= false;
	// 오른쪽 위
	bool mbIsDU_Idle	= false;
	bool mbIsDD_Idle	= false;

	bool mbIsDownMove = false;
	bool mbIsUpMove = false;
	bool mbIsSideMove = false;
	bool mbIsDU_Move = false;
	bool mbIsDD_Move = false;

	bool mbIsDirectUp = false;
	bool mbIsDirectDown = false;
	bool mbIsDirectLeft = false;
	bool mbIsDirectRight = false;

protected:
	// Direct(Flip) 상태 값
	bool mbIsDirect = false;


public:
	void SetDirect(const bool& _ActiveFlip)
	{
		mbIsDirect = _ActiveFlip;
	}

	bool GetDirect()
	{
		return mbIsDirect;
	}

	// Direct Move
public:
	// Setter
	void SetIsDirectUp(const bool& _Active)
	{
		mbIsDirectUp = _Active;
	}

	void SetIsDirectDown(const bool& _Active)
	{
		mbIsDirectDown = _Active;
	}

	void SetIsDirectLeft(const bool& _Active)
	{
		mbIsDirectLeft = _Active;
	}

	void SetIsDirectRight(const bool& _Active)
	{
		mbIsDirectRight = _Active;
	}

	// Getter
	bool GetIsDirectUp()
	{
		return mbIsDirectUp;
	}

	bool GetIsDirectDown()
	{
		return mbIsDirectDown;
	}

	bool GetIsDirectLeft()
	{
		return mbIsDirectLeft;
	}

	bool GetIsDirectRight()
	{
		return mbIsDirectRight;
	}

	//Setter
public:
	void SetIsDownIdle(const bool& _Active)
	{
		mbIsDown_Idle = _Active;
	}

	void SetIsDownMove(const bool& _Active)
	{
		mbIsDownMove = _Active;
	}

	void SetIsUpIdle(const bool& _Active)
	{
		mbIsUp_Idle = _Active;
	}

	void SetIsUpMove(const bool& _Active)
	{
		mbIsUpMove = _Active;
	}

	void SetIsSideIdle(const bool& _Active)
	{
		mbIsSide_Idle = _Active;
	}

	void SetIsSideMove(const bool& _Active)
	{
		mbIsSideMove = _Active;
	}

	void SetIsDUIdle(const bool& _Active)
	{
		mbIsDU_Idle = _Active;
	}

	void SetIsDUMove(const bool& _Active)
	{
		mbIsDU_Move = _Active;
	}

	void SetIsDDIdle(const bool& _Active)
	{
		mbIsDD_Idle = _Active;
	}

	void SetIsDDMove(const bool& _Active)
	{
		mbIsDD_Move = _Active;
	}

public:
	//Getter
	bool GetIsDownIdle()
	{
		return mbIsDown_Idle;
	}

	bool GetIsDownMove()
	{
		return mbIsDownMove;
	}

	bool GetIsUpIdle()
	{
		return mbIsUp_Idle;
	}

	bool GetIsUpMove()
	{
		return mbIsUpMove;
	}

	bool GetIsSideIdle()
	{
		return mbIsSide_Idle;
	}

	bool GetIsSideMove()
	{
		return mbIsSideMove;
	}

	bool GetIsDUIdle()
	{
		return mbIsDU_Idle;
	}

	bool GetIsDUMove()
	{
		return mbIsDU_Move;
	}

	bool GetIsDDIdle()
	{
		return mbIsDD_Idle;
	}

	bool GetIsDDMove()
	{
		return mbIsDD_Move;
	}


	// Update
public:
	EOverWorldCupHeadState ComputeState();
	void ApplyState(EOverWorldCupHeadState state);

	
public:
	// Process (PreUpdate)
	void ProcessMovement();
	void ProcessFlip();
	//Process (Update)
	void ProcessInput();
	void UpdateFlip();




private:
	// 현재 프레임의 플레이어 상태
	EOverWorldCupHeadState m_State = EOverWorldCupHeadState::DD_IDLE;
	// 이전 프레임의 상태
	EOverWorldCupHeadState m_PrevState = EOverWorldCupHeadState::DD_IDLE;

protected:
	// 이동 먼지 이펙트 관련 변수
	FLOAT m_MoveTime = 0.f;
	const FLOAT m_MoveDustInterval = 0.4f;

// 시점함수
public:
	virtual BOOL Init()								override;
	virtual BOOL Init(const char* FileName)			override;

	// --- 생명주기 함수 ---
	virtual HRESULT PreUpdate(FLOAT DeltaTime)		override;
	virtual HRESULT Update(FLOAT DeltaTime)			override;
	virtual HRESULT PostUpdate(FLOAT DeltaTime)		override;
	virtual HRESULT Collision(FLOAT DeltaTime)		override;
	virtual HRESULT PreRender(FLOAT DeltaTime)		override;
	virtual HRESULT Render(FLOAT DeltaTime)			override;
	virtual HRESULT PostRender(FLOAT DeltaTime)		override;

	virtual CCupHead_OverWorld_Player* Clone();

public:
	HRESULT SceneDebugRender(FLOAT DeltaTime) override;

public:
	bool	bIsTryingToMove = false;

	void SetTryingToMove(const bool& _Active);
	const bool& GetTryingToMove();

	void	CreateMoveDust();
	void	MoveDustUpdate(float DeltaTime);

protected:
	void	WorldMap_FootstepSoundOn(const bool& _SoundOn);
	void	ZButton_DisappearSoundOn(const bool& _SoundOn);
	void	ZButton_AppearSoundOn(const bool& _SoundOn);
	void	TheRootPack_Menu_Up_SoundOn(const bool& _SoundOn);
};
END