#pragma once
#include "CSceneComponent.h"

BEGIN(Engine)
class CSound;
END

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
	//CSharedPtr<class CSound> mSound;
	
	// 다중으로 Sound를 관리한다.
	
	std::unordered_map<std::string, CSound*> mSounds;

public:
	/// <summary>
	/// 사운드를 추가합니다.
	/// </summary>
	/// <param name="KeyName">사운드를 식별하는 키 이름입니다.</param>
	/// <param name="AssetName">로드할 사운드 에셋의 이름입니다.</param>
	void AddSound(const std::string& KeyName, const std::string& AssetName);

	/// <summary>
	/// 사운드를 추가하며 Loop와 Speed를 설정합니다.
	/// </summary>
	void AddSound(const std::string& KeyName, const std::string& AssetName, bool Loop, float Speed = 1.0f);

	/// <summary>
	/// 사운드 에셋을 추가합니다.
	/// </summary>
	/// <param name="KeyName">사운드를 식별하기 위한 키 이름입니다.</param>
	/// <param name="AssetName">추가할 사운드 에셋의 이름입니다.</param>
	/// <param name="GroupName">사운드가 속할 그룹의 이름입니다.</param>
	/// <param name="Loop">사운드를 반복 재생할지 여부입니다.</param>
	/// <param name="FullPath">사운드 파일의 전체 경로입니다.</param>
	void AddSound(const std::string& KeyName, const std::string& AssetName, const std::string& GroupName, 
		bool Loop, const std::string& FullPath);



	/// <summary>
	/// 지정된 키 이름으로 재생.
	/// </summary>
	/// <param name="KeyName">재생할 항목을 식별하는 키 이름</param>
	void Play(const std::string& KeyName, float Volume = 1.0f);

	/// <summary>
	/// 지정된 키 이름으로 사운드를 중지 합니다.
	/// </summary>
	/// <param name="KeyName">중지할 작업을 식별하는 키 이름</param>
	void Stop(const std::string& KeyName);

	/// <summary>
	/// 모든 사운드를 정지
	/// </summary>
	void StopAll();

	/// <summary>
	/// 지정된 키 이름에 해당하는 항목이 재생 중인지 확인.
	/// </summary>
	/// <param name="KeyName">확인할 항목의 키 이름</param>
	/// <returns>항목이 재생 중이면 true를, 그렇지 않으면 false를 반환합니다.</returns>
	bool IsPlaying(const std::string& KeyName);

public:
	virtual BOOL Init();
	virtual BOOL Init(const char* FileName);
	virtual HRESULT Update(float DeltaTime);
	virtual CAudioComponent* Clone();
};
END
