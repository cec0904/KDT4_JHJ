#pragma once

BEGIN(Client)
enum eBLADESTATUS
{
	BS_NONE = 0,
	BS_EXTEND,
	BS_MAINTAIN,
	BS_RETURN,
	BS_END
};
END

BEGIN(Client)
namespace PlayerState
{
	enum Type
	{
		NONE,
		MOVE,
		ATTACK
	};
}
END