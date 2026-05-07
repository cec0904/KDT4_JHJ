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
	Line2D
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
	Monster,
	PlayerAttack,
	MonsterAttack,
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
	Texture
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

END
