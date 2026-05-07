#pragma once
#include "Engine_Defines.h"

BEGIN(Engine)
class CProfileManager
{
	DECLARE_SINGLETON(CProfileManager)

private:
	CProfileManager();
	virtual ~CProfileManager();

private:
	//맵이라는 자료구조를 사용할거다 <키값: string, 벨류값 : FCollisionProfile> 형식으로 저장할것이다. 
	std::unordered_map<std::string, FCollisionProfile*> mProfileMap;

public:
	HRESULT Initialize();

	//프로파일 생성 
	bool CreateProfile(
		const std::string& Name, 
		ECollisionChannel Channel, 
		bool Enable, 
		ECollisionInteraction Interaction);


	//원하는 프로파일의 상호작용할 채널의 충돌 여부를 변경해준다. 
	bool SetInteraction(
		const std::string& Name, 
		ECollisionChannel Channel, 
		ECollisionInteraction Interaction);

	//충돌여부 
	bool SetEnable(const std::string& Name, bool Enable);


	FCollisionProfile* FindProfile(const std::string& Name);

private:
	void Free();
};
END

