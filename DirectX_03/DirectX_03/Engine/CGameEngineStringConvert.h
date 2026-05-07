#pragma once
#include <Engine/Engine_Defines.h>

class CGameEngineStringConvert final
{
private:
	CGameEngineStringConvert();
	NO_COPY(CGameEngineStringConvert)

	virtual ~CGameEngineStringConvert();

public:
	static std::string ConsoleWStringToString(const std::wstring& _wstr);
	static std::wstring ConsoleStringToWString(const std::string& _str);

protected:

public:

};

