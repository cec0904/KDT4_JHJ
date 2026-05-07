#pragma once

BEGIN(Client)
enum class EBulletOption
{
	Normal,
	Bound
};
END

BEGIN(Client)
enum class TalonDir
{
	UP,
	LEFT,
	RIGHT,
	DOWN
};
END

BEGIN(Client)

namespace EIntroType
{
	enum Type
	{
		None,
		Farm,
		Dragon,
		End
	};
}
END

BEGIN(Client)
namespace AnimationActivityState
{
	enum Type
	{
		None,
		Playing,
		End,
		Max
	};
}
END

BEGIN(Client)
namespace Bullet_Type
{
	enum Type
	{
		None,
		CPeashooter,
		Spread,
		Max
	};
}
END

BEGIN(Client)
namespace ESpreadPattern
{
	enum Type
	{
		None,
		// 원형 등분
		Circle,   
		// 부채꼴(양 끝 포함)
		Fan,
		Max
	};
}
END

BEGIN(Client)
namespace EDust_Ex_Type
{
	enum Type
	{
		None,
		EX_UP,
		Ex_Down,
		Ex_Straight,
		Ex_DiagonalUp,
		Ex_DiagonalDown,
		Max
	};
}
END

BEGIN(Client)
namespace ELevelType
{
	enum Type
	{
		None,
		TitleLevel,
		TutorialLevel,
		OverWorldLevel,
		FarmLevel,
		DragonLevel,
		EndingLevel,
		Count
	};

}
END