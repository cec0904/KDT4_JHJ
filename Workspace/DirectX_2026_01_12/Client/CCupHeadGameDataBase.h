#pragma once
#include <Engine/Engine_Defines.h>
#include "Client_Defines.h"

BEGIN(Client)
class CCupHeadGameDataBase
{
public:
	static CCupHeadGameDataBase DataAcess;
public:
	CCupHeadGameDataBase();
	virtual ~CCupHeadGameDataBase();

	CCupHeadGameDataBase(const CCupHeadGameDataBase& _Other) = delete;
	CCupHeadGameDataBase(CCupHeadGameDataBase&& _Other) noexcept = delete;
	CCupHeadGameDataBase& operator=(const CCupHeadGameDataBase& _Other) = delete;
	CCupHeadGameDataBase& operator=(CCupHeadGameDataBase&& _Other) noexcept = delete;


protected:

public:
	/// <summary>
	/// CupHead(MugMan)가 받는 데미지
	/// </summary>
	const int PLAYER_DAMAGE = 1;

	/// <summary>
	/// CupHead(MugMan)의 최대 체력
	/// </summary>
	const int PLAYER_HP = 3;

public:
	/// <summary>
	/// FarmLevel의 감자 보스의 최대 체력
	/// </summary>
	const int POTATO_BOSS_HP = 100;

	/// <summary>
	/// FarmLevel의 양파 보스의 최대 체력
	/// </summary>
	const int ONION_BOSS_HP = 150;

	/// <summary>
	/// FarmLevel의 당근 보스의 최대 체력
	/// </summary>
	const int CARROT_BOSS_HP = 200;

	/// <summary>
	/// 용 보스 페이지1
	/// </summary>
	const int DRAGON_PHASE1_HP = 150;

	/// <summary>
	/// 용 보스 페이지2
	/// </summary>
	const int DRAGON_PHASE2_HP = 150;

public:
	/// <summary>
	/// 감자 보스 이미지 Crop할 때 걸리는 시간
	/// </summary>
	const float POTATO_CROP_TIMER = 3.5f;

	/// <summary>
	/// 양파 보스 이미지 Crop할 때 걸리는 시간
	/// </summary>
	const float ONION_CROP_TIMER = 6.5f;

	/// <summary>
	/// 당군 보스 이미지 Crop할 때 걸리는 시간
	/// </summary>
	const float CARROT_CROP_TIMER = 6.5f;

	/// <summary>
	/// 기본적인 보스들 피격 당할 시 빨간색으로 변하는 시간
	/// </summary>
	const float DAMAGE_EFFECT_DURATION = 0.5f;

	/// <summary>
	/// 당근 미사일 피격 당할 시 빨간색으로 변하는 시간
	/// </summary>
	const float CarrotilleryProjectile_DAMAGE_EFFECT_DURATION = 0.2f;

	/// <summary>
	/// 보스 몬스터 Faint 상태일 때, 폭팔 이펙트 지속 시간
	/// </summary>
	const float BOSS_EXPLOSION_EFFECT_DURATION = 0.5f;

	/// <summary>
	/// 보스들 Crop으로 넘어가지 않고 Faint 애니메이션을 보여주는 지속 시간
	/// </summary>
	float SHRINK_TIMER = 2.0f;

public:
	/// <summary>
	/// 감자 보스 클리어 했는지 확인하는 플래그
	/// </summary>
	bool bIsPotatoClear = false;

	/// <summary>
	/// 양파 보스 클리어 했는지 확인하는 플래그
	/// </summary>
	bool bIsOnionClear = false;

	/// <summary>
	/// 당근 보스 클리어 했는지 확인하는 플래그
	/// </summary>
	bool bIsCarrotClear = false;

	/// <summary>
	/// 최종적으로 Farm Level 클리어 했는지 확인하는 플래그
	/// </summary>
	bool bCFarmLevelClear = false;


	/// <summary>
	/// 드래곤 페이지1 클리어
	/// </summary>
	bool bCDragonPhase1Clear = false;

	/// <summary>
	/// 드래곤 페이지2 클리어
	/// </summary>
	bool bCDragonPhase2Clear = false;

	/// <summary>
	/// 최종적으로 Dragon Level 레벨 클리어 했는지 확인하는 플래그
	/// </summary>
	bool bCDragonLevelClear = false;

	/// <summary>
	/// 각 스테이지 클리어한 횟수 (나중에 엔딩 씬으로 넘어가기 위한 변수)
	/// </summary>
	int iClearCount = 0;

	/// <summary>
	/// Ready UI를 활성화 해야하는 지 확인하는 플래그
	/// </summary>
	bool bIsReady = false;

	/// <summary>
	/// KnockOut UI를 활성화 해야하는 지 확인하는 플래그
	/// </summary>
	bool bIsKnockOut = false;

	/// <summary>
	/// YouDied UI를 활성화 해야하는 지 확인하는 플래그
	/// </summary>
	bool bIsYouDied = false;


public:
	/// <summary>
	/// 당근 미사일 날아가는 속도
	/// </summary>
	const float mCarrotilleryProjectileSpeed = 200.f;

	/// <summary>
	/// 당근 미사일이 파괴되는 Y 위치 값
	/// </summary>
	const float mCarrotilleryProjectileDestoryYPos = -200.0f;

	/// <summary>
	/// 당근 미사일의 회전 속도
	/// </summary>
	const float mCarrotilleryProjectileTurnSpeed = 3.0f;

	/// <summary>
	/// 당근 미사일의 유도 활성화 타이머 값
	/// </summary>
	const float mCarrotilleryProjectileHomingTimer = 60.0f;

	/// <summary>
	/// 당근 미사일의 체력
	/// </summary>
	const int	mCarrotilleryProjectileHp = 3;

	/// <summary>
	/// 당근 빔 속도
	/// </summary>
	const float mCarrotBeamProjectileSpeed = 500.f;

	/// <summary>
	/// 당근 빔 파괴되는 Y 위치 값
	/// </summary>
	const float mCarrotBeamProjectileDestoryYPos = -200.0f;

	/// <summary>
	/// 패리 후 무적 시간
	/// </summary>
	const float mParryinvincibilityTimer = 2.0f;

	/// <summary>
	/// 데이터 정보들 초기화 하는 함수
	/// </summary>
	/// <returns>성공 여부</returns>
	bool		SetDataBaseReset();


	bool		SetDataBaseReadyReset();

	/// <summary>
	/// KnockOut 활성화 리셋 함수
	/// </summary>
	/// <returns>성공 여부</returns>
	bool		SetDataBaseKnockOutReset();


	/// <summary>
	/// YouDied 활성화 리셋 함수
	/// </summary>
	/// <returns></returns>
	bool		SetDataBaseYouDiedReset();

	/// <summary>
	/// 각 스테이지 클리어한 횟수를 반환하는 함수
	/// </summary>
	/// <returns>각 스테이자 클리어한 횟수</returns>
	const int& GetClearCount();

	/// <summary>
	/// 해당 값으로 클리어한 횟수를 설정하는 함수
	/// </summary>
	/// <param name="_Count">설정하고 싶은 횟수</param>
	void		SetClearCount(const int& _Count);

	/// <summary>
	/// 해당 값으로 하나씩 클리어한 횟수를 더해주는 함수
	/// </summary>
	/// <param name="_AddCount">증감하고 싶은 수</param>
	void		AddClearCount(const int& _AddCount);

public:
	// CupHead Postion
#pragma region Tutorial Level
#if defined(_DEBUG)
	CONST Engine::FVector3D FCupHeadTutorialPostion = { -2764.0f, 150.0f, 0.0f };
#else
	CONST Engine::FVector3D FCupHeadTutorialPostion = { -2764.0f, 200.0f, 0.0f };
#endif
#pragma endregion Tutorial Level


#pragma region OverWorld Level
	Engine::FVector3D FCupHeadOverWorldPostion = { -1191.21f, 250.29f, 0.0f };
#pragma endregion OverWorld Level

#pragma region Farm Level
#if defined(_DEBUG)
	CONST Engine::FVector3D FCupHeadFarmLevelPostion = { -250.0f, -50.0f, 0.0f };
#else
	CONST Engine::FVector3D FCupHeadFarmLevelPostion = { -250.0f, 0.0f, 0.0f };
#endif
#pragma endregion Farm Level


#pragma region DragonLevelYPostion
#if defined(_DEBUG)
	CONST FLOAT FCupHeadDragonLevelPostion = 500.0f;
#else
	CONST FLOAT FCupHeadDragonLevelPostion = 450.0f;
#endif
#pragma endregion DragonLevelYPostion


	Engine::FVector3D EnterFarmPlayerPos = {};

	Engine::FVector3D EnterDragonPlayerPos = {};



	/// <summary>
	/// Peashooter 발사 간격 시간
	/// </summary>
	const FLOAT		m_PeashooterFireTime = 0.12f;

	/// <summary>
	/// Spread 발사 간격 시간
	/// </summary>
	const FLOAT		m_SpreadFireTime = 0.20f;

	CONST INT		mShareDamageValue = 1;
	CONST FLOAT		mSpreadDamageValue = 1.0f;
	CONST FLOAT		mPeashooterDamageValue = 1.0f;


	/// <summary>
	/// Peashooter_EX 속도
	/// </summary>
	CONST FLOAT		mPeashooter_EX_Speed = 500.0f;

	/// <summary>
	/// Peashooter_EX 데미지
	/// </summary>
	CONST INT		mPeashooter_EX_DamageValue = 10;

	/// <summary>
	/// Spread_EX 속도
	/// </summary>
	CONST FLOAT		mSpread_EX_Speed = 500.0f;

	/// <summary>
	/// Spread_EX 데미지
	/// </summary>
	CONST INT		mSpread_EX_Damage_Value = 20;

	/// <summary>
	/// Spread 발사 라이프 타임
	/// </summary>
	CONST FLOAT		m_SpreadLifeTime = 3.0f;

	/// <summary>
	/// 드래곤 보스 메테오 카운트
	/// </summary>
	CONST int mMaxMeteorCount = 3;


public:
	/// <summary>
	/// 구름이 생성되는 시간 간격 (초)
	/// </summary>
	CONST float CLOUD_SPAWN_INTERVAL = 2.5f;
	//CONST float CLOUD_SPAWN_INTERVAL = 1.5f;
	//CONST float CLOUD_SPAWN_INTERVAL = 5.0f;

	/// <summary>
	/// 구름의 이동 속도
	/// </summary>
	//CONST float CLOUD_MOVE_SPEED = -150.0f;
	CONST float CLOUD_MOVE_SPEED = -120.0f;

	/// <summary>
	/// 드래곤 레벨 점프력 증가
	/// </summary>
	CONST float DRAGON_LEVEL_JUMP_POWER = 900.0f;

public:
	/// <summary>
	/// 플레이어 사망(Ghost) 후 씬 전환까지 걸리는 시간
	/// </summary>
	CONST float GAME_OVER_DELAY = 3.0f;

	CONST float GHOST_RISE_SPEED = 150.0f;

public:
	/// <summary>
	/// FireWork 움직이는 속도 값
	/// </summary>
	CONST float FIREWORK_SPEED = 200.0f;

	/// <summary>
	/// FireWork 체공시간
	/// </summary>
	CONST float FIREWORK_AIR_TIME = 1.5f;

	/// <summary>
	/// FireWork 점프 파워
	/// </summary>
	CONST float FIREWORK_JUMP_POWER = 1200.0f;

	CONST float FIREWORK_GRAVITY = 2000.0f;


public:
	bool	bIsMenuUpSound = false;

public:
	// HP 치트 켜짐 여부
	bool	bCheatHPMode = false;
	// 카드 치트 켜짐 여부
	bool	bCheatCardMode = false;     

	// 치트 켜기 전의 원래 HP 저장
	int		iOriginalHP = 3;

	// 치트 켜기 전의 원래 카드 스택 저장
	int		iOriginalCardStack = 0;     

	// 리스폰 시 천천히 떨어지는 속도
	const float RESPAWN_FALL_SPEED = -300.0f;
};
END

