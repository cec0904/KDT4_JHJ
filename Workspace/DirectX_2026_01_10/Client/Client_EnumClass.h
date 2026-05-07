#pragma once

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

BEGIN(Client)
namespace EInputGroupType
{
	const std::string CupHead_Field = "CupHead_Field";
	const std::string CupHead_Field_Basic_Attack = "CupHead_Field_Basic_Attack";
	const std::string CupHead_Field_Door_Interaction = "CupHead_Field_Door_Interaction";

	const std::string CupHead_OverWorld = "CupHead_OverWorld";
	const std::string CupHead_OverWorld_PopUp = "CupHead_OverWorld_PopUp";

	const std::string CupHead_Level_Enter = "CupHead_Level_Enter";
	const std::string CupHead_Level_Exit = "CupHead_Level_Exit";
}
END

BEGIN(Client)
namespace ERespawnMode
{
	enum Type
	{
		SlowFall,
		NearestPlatform
	};
}


END