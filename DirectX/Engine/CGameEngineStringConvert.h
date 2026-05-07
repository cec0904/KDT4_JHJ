#pragma once
#include <Engine/Engine_Defines.h>

class CGameEngineStringConvert final
{
private:
	CGameEngineStringConvert();
	NO_COPY(CGameEngineStringConvert)

	virtual ~CGameEngineStringConvert();

public:
	static std::string	ConsoleWStringToString(const std::wstring& _wstr);
	static std::wstring ConsoleStringToWString(const std::string& _str);

	template <typename T>
	static std::wstring ConsoleVariableToWsting(const T Value)
	{
		std::wstring Str = std::to_wstring(Value);



		return Str;
	}

protected:

public:

};

