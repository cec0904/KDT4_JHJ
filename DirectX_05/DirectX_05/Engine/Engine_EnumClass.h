#pragma once


namespace Engine
{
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
		OBB2D
	};
}
