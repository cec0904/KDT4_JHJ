#pragma once
#include "CSceneComponent.h"


BEGIN(Engine)
class CAudioComponent : public CSceneComponent
{
	//씬이랑 오브젝트 모두 사용할거같다.
	friend class CScene;
	friend class CSceneObject;

protected:
	CAudioComponent();
	CAudioComponent(const CAudioComponent& Com);
	CAudioComponent(CAudioComponent&& Com);
	virtual ~CAudioComponent();

protected:
	CSharedPtr<class CSound> mSound;

public:
	void SetSound(const std::string& Name);
	void SetSound(const std::string& Name, const std::string& GroupName, bool Loop, const char* FileName);
	void LoadSoundFullPath(const std::string& Name, const std::string& GroupName, bool Loop, const char* FullPath);

public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);
	virtual HRESULT Update(float DeltaTime);
	virtual CAudioComponent* Clone();
};
END
