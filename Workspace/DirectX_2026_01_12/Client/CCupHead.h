#pragma once
#include <Engine/CSceneObject.h>
#include <Engine/CGameEngineCooldownTimer.h>

BEGIN(Engine)
template<typename T>
class CSharedPtr;

class CColliderBase;
class CAnimation2D;
class CColliderOBB2D;
class CMovementComponent;
class CSceneComponent;
class CSpriteComponent;
class CAudioComponent;
END

BEGIN(Client)
class CCupHeadGameDataBase;
END

BEGIN(Client)
class CPeashotSparkEffect;
END

BEGIN(Client)
enum class ECupHeadState
{
	None,
	Idle,				// 기본 대기 상태
	Run,				// 달리기
	Jump,				// 점프(상승 중)
	Fall,				// (하강 중)
	Up,					// 위 보기
	DuckIdle,			// 앉아서 대기
	Duck,				// 앉는 동작 (애니메이션 전환용)
	RunDiagUpShoot,		// 대각선 위로 달리며 쏘기
	ShootStraight,		// 서서 정면으로 쏘기
	DuckShoot,			// 앉아서 쏘기
	ShootUp,			// 서서 위로 쏘기
	RunShoot,			// 달리면서 쏘기

	Holding_Up,				// 홀드중이면서, 위로 조준
	Holding_DiagonalUp,		// 홀드 중이면서, 대각선 위로 조준
	Holding_DiagonalDown,	// 홀드 중이면서, 대각선 아래로 조준
	Holding_Down,			// 홀드 중이면서, 아래로 조준
	Holding_Shoot,			// 홀드 중이면서, 조준

	Holding_DiagonalUp_Shoot,	// 홀드 중이면서, 대각선으로 위쪽 조준하면서 쏜다.
	Holding_DiagonalDown_Shoot, // 홀드 중이면서, 대각선으로 아래쪽 조준하면서 쏜다.
	Holding_Up_Shoot,			// 홀드 중이면서, 위로 조준하면서 쏜다.
	Holding_Down_Shoot,			// 홀드 중이면서, 아래로 조준하면서 쏜다.

	Bottom_Dash,					// 점프는 안하고, 그냥 대쉬를 하면 나간다
	Air_Dash,						// 점프후에 대쉬

	Parry_Pink,						// ParryPink
	Potal,
	Intro_Animation,
	Faint,
	Hit,								// 피격 상태
	Ghost,								// 유령 상태 모드(사망)


///////////////////////////////////////////////// 

	EX_Straight,        // 정면
	EX_Up,              // 위 (기존에 있었음)
	EX_Down,            // 아래 (점프 중일 때만 가능)
	EX_DiagonalUp,      // 대각선 위
	EX_DiagonalDown,    // 대각선 아래

};
END

BEGIN(Client)
class CCupHead : public CSceneObject
{
	friend class CScene;

public:
	CCupHead();
	CCupHead(const CCupHead& Prototype);
	CCupHead(CCupHead&& Prototype) noexcept;
	virtual ~CCupHead();

protected:
	bool mbCheat = false;
protected:
	// 현재 밟고 있는 이동 플랫폼
	Engine::CSceneObject* m_CurrentPlatform = nullptr;

public:
	void SetCurrentPlatform(Engine::CSceneObject* platform)
	{
		m_CurrentPlatform = platform;
	}

	Engine::CSceneObject* GetCurrentPlatform() const
	{
		return m_CurrentPlatform;
	}

protected:
	// EX 스킬 사용 중인지 체크 하는 플래그 변수
	bool m_bIsUsingEX = false;

	// 현재 어떤 EX 스킬 상태인지 저장
	ECupHeadState m_CurrentEXState = ECupHeadState::None;

public:
	// EX 애니메이션 종료 콜백 함수
	void OnExAnimationEnd();

	/// <summary>
	/// EX 스킬 상태 정해주는 함수(여기서 이펙트 처리 해주면 될듯)
	/// </summary>
	void TryUseEXSkill();

protected:
	// --- 컴포넌트 및 주요 멤버 변수들 ---
	CAnimation2D* mAnimation = nullptr;
	Engine::CSharedPtr<Engine::CSceneComponent> mRoot;
	Engine::CSharedPtr<Engine::CSpriteComponent> mSprite;
	Engine::CSharedPtr<Engine::CMovementComponent> mMovement;
	Engine::CSharedPtr<Engine::CColliderOBB2D> mBody;

	Engine::CSharedPtr<Engine::CAudioComponent> mAudio;

	// --- 센서 및 충돌 관련 변수들 ---
	CSharedPtr<Engine::CColliderOBB2D> m_TopSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_BottomSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_LeftSensor;
	CSharedPtr<Engine::CColliderOBB2D> m_RightSensor;

	BOOL m_bIsBlockedUp = FALSE;
	BOOL m_bIsBlockedDown = FALSE;
	BOOL m_bIsBlockedLeft = FALSE;
	BOOL m_bIsBlockedRight = FALSE;
	FLOAT m_Opacity = 1.0f;




protected:
	// 점프 변수들
	// 현재 수직 속도
	FLOAT m_VerticalVelocity = 0.0f;
	// 중력 가속도 
	FLOAT m_Gravity = -2500.0f;
	// 점프 초기 속도 (기본 점프 높이)
	FLOAT m_JumpPower = 800.0f;
	// 추가 상승 가속도 (키를 누를 떄 추가되는 힘)
	FLOAT m_JumpHoldAcceleration = 1000.0f;
	// 누르는 시간 (0.2초로 늘림)
	FLOAT m_MaxJumpHoldTime = 0.5f;
	// 누른 시간
	FLOAT m_JumpHoldTimer = 0.0f;
	// 최대 낙하 속도
	FLOAT m_MaxFallSpeed = -1600.0f;

	// ✅ 추가: 기본 점프력 저장 (레벨별 복원용)
	FLOAT m_DefaultGravity = -2500.0f;
	FLOAT m_DefaultJumpPower = 800.0f;

	bool m_bIslanding = false;
	bool m_bIsPrevJump = false;

	bool m_bOnceJumpDust = false;

public:
	// ✅ 추가: 점프력 설정 함수
	void SetJumpPower(FLOAT jumpPower)
	{
		m_JumpPower = jumpPower;
	}

	void SetGravity(FLOAT gravity)
	{
		m_Gravity = gravity;
	}

	// ✅ 추가: 기본값으로 복원
	void ResetJumpPower()
	{
		m_JumpPower = m_DefaultJumpPower;
		m_Gravity = m_DefaultGravity;
	}
protected:
	Engine::CGameEngineCooldownTimer m_FirePeashooter;
	Engine::CGameEngineCooldownTimer m_FireSpread;
	Engine::CGameEngineCooldownTimer m_ParryInvincibilityTimer;

	// 발사 순서를 기억하기 위한 카운터 변수
	int m_projectileSet = 0;

protected:
	// 이동 먼지 이펙트 관련 변수
	FLOAT m_MoveTime = 0.f;
	const FLOAT m_MoveDustInterval = 0.4f;

protected:
	// 공중 대쉬는 더 빠르게!
	// 지상 대쉬 속도
	FLOAT m_DashPower = 700.0f;
	// 공중 대쉬 속도 (더 빠름)
	FLOAT m_AirDashPower = 700.0f;
	FLOAT m_DashDuration = 0.5f;
	FLOAT m_DashCooldown = 1.0f;
	FLOAT m_DashTimer = 0.0f;
	FLOAT m_DashCooldownTimer = 0.0f;
	bool m_bIsDashing = false;        // 대쉬 애니메이션 재생 중
	bool m_bDashMoving = false;       // 실제 대쉬 이동 중
	bool m_bCanDash = true;
	bool m_bDashUsedInAir = false;
	bool m_bIsAirDashing = false;     // 공중 대쉬 중인지 (중력 무시용) - 추가!

	// 이전 프레임 대쉬 입력 상태
	bool m_bPrevDashRightPressed = false;
	bool m_bPrevDashLeftPressed = false;

	bool m_bIsDash = false;
	bool m_bIsPrevDash = false;

protected:
	// 땅에 있는지 여부
	bool m_bIsGrounded = false;
	// 점프 키 입력 여부
	bool m_bJumpPressed = false;
	// 현재 점프 중인지
	// (점프 취소 가능 상태)
	bool m_bIsJumping = false;

	// 파란 픽셀 있는지
	bool m_bIsOnThroughPlatform = false;
	bool m_bIsFallingThrough = false; // 통과중인가? 

	// 현재 홀드 중인지
	bool m_bIsHeld = false;

protected:
	// --- 캐릭터의 현재 상태를 나타내는 플래그 변수들 ---
	bool mUp = false;
	bool mDirect = false; // true: 왼쪽, false: 오른쪽
	bool mDuck = false;
	bool mRight = false;
	bool mLeft = false;
	bool mDucking = false;
	bool mShooting = false;

	bool mTryingToMoveDiagonallyUp = false;
	bool mTryingToMoveDiagonallyDown = false;

	bool mIsFaint = false;


protected:
	// Parry
	bool mIsParry = false;

	//Parry가 가능한지 불가능한지
	bool bIsParryable = false;

protected:
	bool    m_bIsInvincible = false;      // 무적 상태 여부
	float   m_InvincibleTimer = 0.0f;     // 무적 지속 시간 타이머
	float   m_BlinkTimer = 0.0f;          // 깜빡임 타이머
	const float m_MaxInvincibleTime = 3.0f; // 무적 시간 (3초 정도로 설정)


public:
	void SetDoorInteractable(bool bInteractable);
private:
	// 현재 프레임의 플레이어 상태
	ECupHeadState m_State = ECupHeadState::Idle;
	// 이전 프레임의 상태
	ECupHeadState m_PrevState = ECupHeadState::Idle;


public:
	const ECupHeadState& GetCurrentState()
	{
		return m_State;
	}

	const ECupHeadState& GetPreveState()
	{
		return m_PrevState;
	}

private:
	/**
	 * \brief 현재 입력 플래그를 기반으로 이번 프레임의 상태
	 * \return 이번 프레임에 적용되어야 할 ECupHeadState
	 */
	ECupHeadState ComputeState();

	/**
	 * \brief 결정된 상태를 실제 애니메이션과 캐릭터 속성
	 * \param state 적용할 새로운 상태
	 */
	void ApplyState(ECupHeadState state);

public:
	bool GetIsFaint() const
	{
		return mIsFaint;
	}

	void SetIsFaint(const bool& _Active)
	{
		mIsFaint = _Active;
	}

	bool GetIsParry() const
	{
		return mIsParry;
	}

	bool GetIsDashing() const
	{
		return m_bIsDashing;
	}

	void SetIsDashing(const bool& _IsDashing)
	{
		m_bIsDashing = _IsDashing;
	}

	bool GetCanDash() const
	{
		return m_bCanDash;
	}

	bool GetIsLanding() const
	{
		return m_bIslanding;
	}
public:

	void SetDirect(const bool& _Direct)
	{
		mDirect = _Direct;
	}

	void SetParry(const bool& _Parry)
	{
		mIsParry = _Parry;
	}

	void SetDuck(const bool& _Duck)
	{
		mDuck = _Duck;
	}

	void SetUp(const bool& _Up)
	{
		mUp = _Up;
	}

	void SetRight(const bool& _Right)
	{
		mRight = _Right;
	}

	void SetLeft(const bool& _Left)
	{
		mLeft = _Left;
	}

	void SetDucking(const bool& _Ducking)
	{
		this->mDucking = _Ducking;
	}

	void SetShooting(const bool& _Shooting)
	{
		this->mShooting = _Shooting;
	}

	void SetJumpPressed(const bool& _JumpPressed)
	{
		this->m_bJumpPressed = _JumpPressed;
	}

	void SetIsGrounded(const bool& _IsGrounded)
	{
		this->m_bIsGrounded = _IsGrounded;
	}

	// 홀드 중인지 Setter
	void SetIsHeld(const bool& _IsHeld)
	{
		this->m_bIsHeld = _IsHeld;
	}

	void SetLanding(const bool& _IsLanding)
	{
		this->m_bIslanding = _IsLanding;
	}

public:
	bool GetDirect() const
	{
		return mDirect;
	}

	bool GetDuck() const
	{
		return mDuck;
	}

	bool GetUp() const
	{
		return mUp;
	}

	bool GetRight() const
	{
		return mRight;
	}

	bool GetLeft() const
	{
		return mLeft;
	}

	bool GetDucking() const
	{
		return mDucking;
	}

	bool GetShooting() const
	{
		return mShooting;
	}

	bool GetJumpPressed() const
	{
		return m_bJumpPressed;
	}

	bool GetIsGrounded() const
	{
		return m_bIsGrounded;
	}

	bool GetIsHeld() const
	{
		return m_bIsHeld;
	}

public:
	// --- Sensor Setter ---
	void SetBlockUp(const bool& _Block)
	{
		m_bIsBlockedUp = _Block;
	}

	void SetBlockRight(const bool& _Block)
	{
		m_bIsBlockedRight = _Block;
	}

	void SetBlockLeft(const bool& _Block)
	{
		m_bIsBlockedLeft = _Block;
	}

	void SetBlockBottom(const bool& _Block)
	{
		m_bIsBlockedDown = _Block;
	}

public:
	// --- Sensor Getter ---
	bool GetBlockUp() const
	{
		return m_bIsBlockedUp;
	}

	bool GetBlockRight() const
	{
		return m_bIsBlockedRight;
	}

	bool GetBlockLeft() const
	{
		return m_bIsBlockedLeft;
	}

	bool GetBlockBottom() const
	{
		return m_bIsBlockedDown;
	}

public:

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

	virtual CCupHead* Clone();

public:
	HRESULT SceneDebugRender(FLOAT DeltaTime) override;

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
	void PlayerBodyCollisionOverlap(const Engine::FVector3D& HitPoint, Engine::CColliderBase* Dest);
	void PlayerBodyCollisionEnd(Engine::CColliderBase* Dest);

public:
	// Update 함수 (PreUpdate)
	void		UpdateFireCooldown(float DeltaTime);
	void		UpdateDashCooldown(float DeltaTime);
	void		UpdateDirect(float DeltaTime);
	void		UpdateGravity(FLOAT DeltaTime);
	void		UpdateDash(FLOAT DeltaTime);
	void		UpdateParryJumpPower();
	void		UpdateGroundedState();

	void		UpdateCreateExEffect(float DeltaTime);

	// 무적 상태 업데이트
	void		UpdateInvincibility(float DeltaTime);
	void		UpdateInvincibilityForParryCooldown(float DeltaTime);

	// Process 함수 (PreUpdate)
	void		ProcessJumpInput();
	void		ProcessDashInput();
	void		ProcessMovement(float DeltaTime);
	void		ProcessPotalEvent();
	void		ProcessGhostState(float DeltaTime);
	

	// Process 함수 (Update)
	void		ProcessInput();
	void		ProcessShooting(float DeltaTime);
	void		ProcessFlipAndDucking();
	void		ProcessParryState();

public:
	// 애니메이션 바인드 함수
	void	DuckReadyEnd();
	void	DuckReadyNotify();
	void	ShootReadyEnd();
	void	ShootReadyNotify();
	void	ShootRunReadyEnd();
	void	ShootRunReadyNotify();
	void	DashRunReadyEnd();
	void	DashRunReadyNotify();
	void	PotalReadyEnd();
	void	PotalReadyNotify();

	void	IntroAnimationEnd();
	void	IntroAnimationNotify();

	// 포탈 체크 bool변수
public:
	bool	m_bIsPortal_in_progress = false;
	bool	m_bIsPortal = false;
	void	PotalAnimationEndCheck();

public:
	void	FirePeashooterBasic(float DeltaTime);
	void	FireSpreadBasic(float DeltaTime);

	/// <summary>
	/// 단발성  Peashooter 탄환을 생성하는 멤버 함수
	/// </summary>
	/// <param name="offsetX">생성될 좌표 X</param>
	/// <param name="offsetY">생성될 좌표 Y</param>
	/// <param name="angle">생성될 때의 오브젝트 각도(Degree)</param>
	void	CreatePeashooter(float offsetX, float offsetY, float angle);

	/// <summary>
	/// 단발성 Peashooter_EX 탄환을 생성하는 함수
	/// </summary>
	/// <param name="offsetX">생성될 좌표 X</param>
	/// <param name="offsetY">생성될 좌표 Y</param>
	/// <param name="angle">생성될 때의 오브젝트 각도</param>
	void	CreatePeashooter_EX(float offsetX, float offsetY, float angle);

	/// <summary>
	/// 단발성 스프레드 탄환을 생성하는 멤버 함수.
	/// </summary>
	/// <param name="offsetX">오프셋 : X</param>
	/// <param name="offsetY">오프셋 : Y</param>
	/// <param name="angle">돌릴 각도</param>
	void	CreateSpread(float offsetX, float offsetY, float angle);

	/// <summary>
	/// 단발성 스프레드_EX 탄환을 생성하는 멤버 함수.
	/// </summary>
	/// <param name="offsetX">오프셋 X</param>
	/// <param name="offsetY">오프셋 Y</param>
	/// <param name="angle">돌릴 각도</param>
	void	CreateSpread_EX(float offsetX, float offsetY, float angle);

	/// <summary>
	/// 여러 발의 Spread 탄환을 생성하는 멤버 함수.
	/// </summary>
	/// <param name="offsetX"> 생성될 오브젝트의 기준 X 위치</param>
	/// <param name="offsetY"> 생성될 오브젝트의 기준 Y 위치</param>
	/// <param name="centerAngle">중심이 되는 발사 각도</param>
	/// <param name="count">생설될 Spread 총알 갯수</param>
	/// <param name="angleStep">Spread 총알 사이의 간격(Degree)</param>
	void	CreateSpreadMulti(float offsetX, float offsetY, float centerAngle, int count = 3, float angleStep = 20.0f);

	/// <summary>
	/// 부채꼴 또는 원의 모양으로 여러 발의 Spread 탄환을 생성하는 함수
	/// </summary>
	/// <param name="offsetX">플레이어 기준</param>
	/// <param name="offsetY">플레이어 기준</param>
	/// <param name="count">발사할 총알의 갯수 8개면 8방향</param>
	/// <param name="startAngle">시작 각도(0도)</param>
	/// <param name="rangeAngle">발사할 전체 범위 각도 (360이면, 원형으로 발사한다.</param>
	/// <param name="pattern">원으로 할 것인지, 부채꼴로 할 것인지</param>
	void	CreateSpreadRadial(float offsetX, float offsetY, int count, float startAngle = 0.0f, float rangeAngle = 360.0f, Client::ESpreadPattern::Type pattern = ESpreadPattern::None);

	/// <summary>
	/// 부채꼴 또는 원의 모양으로 여러 발의 Spread_EX 탄환을 생성하는 함수
	/// </summary>
	/// <param name="offsetX">플레이어 기준</param>
	/// <param name="offsetY">플레이어 기준</param>
	/// <param name="count">발사할 총알의 갯수</param>
	/// <param name="startAngle">시작 각도(0)</param>
	/// <param name="rangeAngle">발사할 전체 범위 각도</param>
	/// <param name="pattern">원으로 할 것인지, 부채꼴로 할 것인지</param>
	void	CreateSpreadRadial_EX(float offsetX, float offsetY, int count, float startAngle = 0.0f, float rangeAngle = 360.0f, Client::ESpreadPattern::Type pattern = ESpreadPattern::None);
	/// <summary>
	/// Peashooter 생성될 때 발동되는 이펙트 함수
	/// </summary>
	/// <param name="offsetX"></param>
	/// <param name="offsetY"></param>
	void	CreateSparkEffect(float offsetX, float offsetY);

	/// <summary>
	/// Spread 생성될 때 발동되는 이펙트 함수
	/// </summary>
	/// <param name="offsetX"></param>
	/// <param name="offsetY"></param>
	void	CreateSpreadEffect(float offsetX, float offsetY);

	void	CreateMoveDust();
	void	CreateJumpDust();
	void	CreateDashDust();
	void	CreateParryEffect();

	void	CreateHitEffect();
	void	CreateCharge_Up_Ex_Effect();
	void	CreateDust_Ex_Effect(const Client::EDust_Ex_Type::Type& DustDirectType);

public:
	// 사운드
	bool	m_bIsShootingSoundPlaying = false;
	bool	m_bIsDashSoundPlaying = false;

	void	Peashooter_SoundOn(const bool& _SoundOn);
	void	Spread_SoundOn(const bool& _SoundOn);
	void	Jump_SoundOn(const bool& _SoundOn);
	void	Land_SoundOn(const bool& _SoundOn);
	void	Dash_SoundOn(const bool& _SoundOn);
	void	EX_ImpactSoundOn(const bool& _SoundOn);

	void	ParrySound(const bool& _SoundOn);
	void	ParrySuccessSound(const bool& _SoundOn);

	// 씬 들어갈씬 애니메이션 설정
public:
	void	ProcessInputPause();
	bool	mIsIntroAnimation = false;
	bool	mIsInputPause = false;
	bool	m_bPrevInputPause = false;


public:
	void	SetInputPause(bool bPause);

	void	SetIntroAnimation(const bool& _Type)
	{
		mIsIntroAnimation = _Type;
	}

	bool	GetIntroAnimation()
	{
		return mIsIntroAnimation;
	}
	// Player Hp
protected:
	int iPlayerHP = CCupHeadGameDataBase::DataAcess.PLAYER_HP;
	int iPlayerEXStack = 0;
	float fMaxEXGauge = 50.0f;
	float fPlayerEXGauge = 0.0f;

	bool IsEXMax = false;

public:
	int GetPlayerExStack()
	{
		return iPlayerEXStack;
	}

	int GetPlayerHP()
	{
		return iPlayerHP;
	}

	void GetPlayerEXGauge(float _EXGauge)
	{
		fPlayerEXGauge = _EXGauge;
	}


public:
	void SetPlayerEXStack(int _StackCount)
	{
		iPlayerEXStack = _StackCount;
	}

	void SetPlayerHP(int _Hp)
	{
		iPlayerHP = _Hp;
	}

	void SetPlayerEXGauge(float _EXGauge)
	{
		fPlayerEXGauge = _EXGauge;
	}

public:
	bool AddPlayerEXStack();

protected:
	bool bIsDoorToOverWorld = false;

public:
	bool GetIsDoorToOverWorld()
	{
		return bIsDoorToOverWorld;
	}

	void SetDoorToOverWorld(const bool& _Check)
	{
		bIsDoorToOverWorld = _Check;
	}

	void TakeDamage(const int& _Damage);

public:
	void CheatModeHp();
	void CheatModeCardStack();

public:
	Client::Bullet_Type::Type mBulletType = Client::Bullet_Type::Type::CPeashooter;

	const UINT GetBulletType()
	{
		return mBulletType;
	}

	void SetBulletType(const UINT& _BulletType)
	{
		mBulletType = static_cast<Client::Bullet_Type::Type>(_BulletType);
	}

public:
	void ProcessBulletTypeChange();

public:
	//게임 오버 타이머
	Engine::CGameEngineCooldownTimer m_GameOverTimer;

	
private:
	/// <summary>
	/// Y축으로 떨어지고, 위에서 스폰을 하는 모드를 설정하는 플래그
	/// </summary>
	bool ActiveFallBelowY = false;
	bool ActiveIsOutOfScreenX = false;

public:
	/// <summary>
	/// Y축으로 지정한 좌표까지 떨어지면, 위로 리스폰 되는 모드를 설정하는 함수
	/// </summary>
	/// <param name="_Active">활성화 여부</param>
	void SetKillPlayerOnFallBelowY(const bool& _Active);
	void SetKillOutOfScreenX(const bool& _Active);

	/// <summary>
	/// 리스폰 모드를 켰는 지 체크하는 함수
	/// </summary>
	/// <returns></returns>
	const bool& IsKillPlayerOnFallBelowY();
	const bool& IsKillOutOfScreenScreenX();

protected:
	void ProcessYPosState(const FLOAT& DeltaTime);
	void ProcessXPosState(const FLOAT& DeltaTime);
		
public:
	// 입력 바인딩 재설정 함수
	void ReBindingInput();

	protected:
		// 리스폰 중인지 확인하는 플래그 (낙하용)
		bool m_bIsRespawning = false;
};
END