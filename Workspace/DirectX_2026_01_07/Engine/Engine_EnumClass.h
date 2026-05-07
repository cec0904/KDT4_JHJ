#pragma once


BEGIN(Engine)

enum class EAxis
{
	NONE = -1,
	X,
	Y,
	Z,
	End
};

//충돌
enum class EColliderType
{
	Collider2D,
	Collider3D
};

//충돌 모양 
enum class EColliderShape
{
	AABB2D,
	Sphere2D,
	OBB2D,
	Line2D,
	Pixel2D, // << 새로운 픽셀맵 충돌체 타입 추가
};

enum class ShaderType
{
	Vertex = 1, // (0x1)
	Pixel = 2, // (0x2)
	Hull = 4, // (0x4)
	Domain = 8, // (0x8)
	Geometry = 16,// (0x10)
	Compute = 32, // (0x20)

	Graphic = Vertex | Pixel | Hull | Domain | Geometry,
	All = Vertex | Pixel | Hull | Domain | Geometry | Compute,
};

/// <summery>
/// 충돌 필터 정보
/// </summery>
enum class ECollisionChannel
{
	Default = 0,
	Player,
	Sensor,
	Monster,
	PlayerAttack,
	CPeashooter_EX,
	CSpread_EX,
	MonsterAttack,
	PixelCollision,
	Through_PixelCollision,
	ParryBead,
	ColliderCollision,
	CSceneChangeCollision,
	StaticObject,
	Farm,
	DragonTower,

	PotatoBossCollider,
	PotatoBossTakingCollider,
	PotatoAttackBall,
	PotatoParryBall,

	OnionBossCollider,
	OnionBossTakingCollider,
	OnionAttackTearsProjectile,
	OnionAttackTearsParryProjectile,

	CarrotTakingCollider,
	CarrotilleryProjectile,
	CarrotBeamProjectile,

	CloudPlatform,
	MeteoProjectile,
	DragonDamageBody,
	FireSmokeCollider,
	DragonBeam,
	DragonParryBeam,
	DragonPixelCollisionMap,

	FireWorkCommon,
	FireWorkAttack,
	End
};

/// <summery>
/// 상호 작용 정보
/// </summery>
enum class ECollisionInteraction
{
	Ignore = 0,
	Collision,
	End
};

//에셋 타입
enum class EAssetType
{
	Mesh,
	Texture,
	Material,
	Animation2D,
	Sound
};

//랜더 스테이트 타입
namespace ERenderStateType
{
	enum Type
	{
		Blend,
		Rasterizer,
		DepthStencil
	};
}

//SceneComponent가 그려질지 여부를 선택한다.
enum class EComponentRender
{
	None,
	Render
};

//랜더 정렬타입
enum class ERenderSortType
{
	None,
	Y,
	Alpha,
	ZOrder
	//추가적으로 만들고싶은 정렬이 있으면 여기에 등록하면 된다. 
};

// Z_Order

namespace Z_Order
{
	enum Type
	{
		None = 0,
		Pixel = 100,
		BackLayer = 101,
		Background = 200,
		BackEffect = 300,
		Object = 400,
		Target = 401,
		Monster = 500,
		Player = 600,
		ActiveObjet,
		BackgrountFrontLeftBrush,
		BackgrountFrontRightBrush,
		FLAG,
		Tree,
		CPeashooter,
		Effect,
		CPeashooter_EX,
		FlameEffect,
		Collider,
		UI = 700,
		FrontLayer,
		FadeIn,
		FadeOut,
		Camera = 800,
		End
	};
}

namespace FarmZorder
{
	enum Type
	{
		None = 0,
		BACKGROUND_FIXEL = 101,
		BACKGROUND_A = 201,
		BACKGROUND_B,

		CARROT_BOSS_NEAR_FRONT,
		CARROT_BOSS,
		CARROT_BOSS_FRONT_DIRT,

		BACKGROUND_C,


		BACKGROUND_D,
		BOSS_GROUND_BACK,
		BOSS_GROUND_BASE,
		BOSS_GROUND_FRONT,
		BOSS_CRY_EFFECT,
		BOSS_BULLET,
		BACK_EFFECT = 300,
		CUPHEAD = 601,
		BACKGROUND_E,
		COLLIDER,
		FRONT_EFFECT,
		UI = 700,
		CAMERA = 801,
		End
	};
}

namespace DragonZorder
{
	enum Type
	{
		None,
		BACKGUOUND_COLMAP,
		BACKGROUND_FIXEL = 101,
		BACKGROUND_SKY = 201,
		DragonDash,
		Clound = 300,
		BackEffect,
		Player = 601,
		Dragon,
		Fire_And_Smoke,
		Tongue,
		FireWork,
		Meteo,
		Debug = 603,
		UI = 700,
		CAMERA = 801,
		End
	};
}

//애니메이션 텍스쳐 타입
enum class EAnimationTextureType
{
	SpriteSheet,
	Frame
};
END
