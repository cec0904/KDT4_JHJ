#pragma once

#include "Engine_Defines.h"
#include "CAnimation2DSequence.h"
#include "CAnimation2DCBuffer.h"

BEGIN(Engine)
class CAnimation2DData;
END

BEGIN(Engine)

class CAnimation2D
{
	friend class CSpriteComponent;

private:
	CAnimation2D();
	CAnimation2D(const CAnimation2D& Anim);
	virtual ~CAnimation2D();

private:
	//상수버퍼
	static CAnimation2DCBuffer* mAnimCBuffer;

public:
	static void CreateCBuffer();
	static void DestroyCBuffer();
	static void DisableAnimation();
	static void SetAnimFlip(bool Flip);

private:
	//현재 씬
	class CScene* mScene = nullptr;
	//주인 SpriteComponent
	class CSpriteComponent* mOwner = nullptr;
	//애니메이션 시퀀스 맵 
	std::unordered_map<std::string, CAnimation2DSequence*> mSequenceMap;
	//현재 재생중인 시퀀스
	CAnimation2DSequence* mCurrentSequence = nullptr;

public:
	bool Init();
	void Update(float DeltaTime);

private:
	CAnimation2DSequence* FindSequence(const std::string& Name);

public:

	// 시퀀스 추가
	bool AddSequence(const std::string& Name, float PlayTime = 1.f, float PlayRate = 1.f, bool Loop = false, bool Reverse = false);

	bool AddSequence(CAnimation2DData* Asset, float PlayTime = 1.f, float PlayRate = 1.f, bool Loop = false, bool Reverse = false);

	void ResetFrame();

	//Setter
	void SetPlayTime(const std::string& Name, float PlayTime);
	void SetPlayRate(const std::string& Name, float PlayRate);
	void SetLoop(const std::string& Name, bool Loop);
	void SetReverse(const std::string& Name, bool Reverse);

	/// <summary>
	/// 애니메이션을 변경하는 함수
	/// </summary>
	/// <param name="Name">변경할 애니메이션 문자열</param>
	void ChangeAnimation(const std::string& Name);
	
	/// <summary>
	/// 애니메이션이 종료되었는지 확인
	/// </summary>
	/// <returns>애니메이션이 종료된 경우 true, 그렇지 않으면 false를 반환.</returns>
	bool IsAnimationEnd() const;

	/// <summary>
	/// 현재 프레임이 지정된 애니메이션의 진행중인 프레임 인덱스와 일치하는지 확인.
	/// </summary>
	/// <param name="animationName">확인할 애니메이션의 이름</param>
	/// <param name="frameIndex">확인할 프레임의 인덱스</param>
	/// <returns>현재 프레임이 지정된 애니메이션의 해당 프레임 인덱스와 일치하면 true를 반환, 그렇지 않으면 false를 반환.</returns>
	bool IsCurrentFrame(const std::string& animationName, int frameIndex) const;
	
	/// <summary>
	/// 특정 프레임에 방금 진입했는지 확인.
	/// </summary>
	/// <param name="animationName">확인할 애니메이션 이름</param>
	/// <param name="frameIndex">확인할 프레임 인덱스 번호</param>
	/// <returns>true, false</returns>
	bool IsFrameJustEntered(const std::string& animationName, int frameIndex) const;

	/// <summary>
	/// 해당 애니메이션이 방금(이번 프레임에) 종료되었는지 확인.
	/// </summary>
	/// <param name="animationName">확인할 애니메이션 이름</param>
	/// <returns>true, false</returns>
	bool IsAnimationJustFinished(const std::string& animationName) const;

	/// <summary>
	/// 현재 프레임의 인덱스를 가져온다.
	/// </summary>
	/// <returns>현재 프레임의 인덱스.</returns>
	int GetCurrentFrameIndex() const;

	/// <summary>
	/// 현재 애니메이션의 문자열을 가져옴.
	/// </summary>
	/// <returns>현재 애니메이션의 이름을 나타내는 문자열.</returns>
	std::string GetCurrentAnimation();

public:
	/// <summary>
	/// 현재 애니메이션의 회전 각도를 설정.
	/// </summary>
	/// <param name="angle">회전 각도 (Degree, 0~360)</param>
	void	SetAnimationRotation(float angle);

	/// <summary>
	/// 현재 애니메이션의 회전 각도를 반환.
	/// </summary>
	/// <returns>회전 각도 반환</returns>
	float	GetAnimationRotation() const;

	/// <summary>
	/// 현재 애니메이션을 특정 각도만큼 추가로 회전
	/// </summary>
	/// <param name="deltaAngle">추가로 회전하고 싶은 각도</param>
	void	AddAnimationRotation(float deltaAngle);

	CAnimation2D* Clone();
	void SetShader();

public:
	//노티파이
	template<typename T>
	void SetEndFunction(const std::string& Name, T* Obj, void(T::* Func)())
	{
		CAnimation2DSequence* Sequence = FindSequence(Name);

		if (!Sequence)
		{
			return;
		}

		Sequence->SetEndFunction<T>(Obj, Func);
	}

	//노티파이 바인드 
	template<typename T>
	void AddNotify(const std::string& Name, int Frame, T* Obj, void(T::* Func)())
	{
		CAnimation2DSequence* Sequence = FindSequence(Name);

		if (!Sequence)
		{
			return;
		}

		Sequence->AddNotify<T>(Name, Frame, Obj, Func);
	}

};

END

