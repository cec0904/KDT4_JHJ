#pragma once
#include "Engine_Defines.h"
#include <functional>
#include <map>
#include <string>

BEGIN(Engine)

// 하나의 상태 (Enter, Update, Exit)
class CState : public CObject
{
	friend class CStateManager;

private:
	std::string mName;
	std::function<void()> mOnEnter = nullptr;
	std::function<void(FLOAT)> mOnUpdate = nullptr;
	std::function<void()> mOnExit = nullptr;

public:
	CState() : CObject() {}
	virtual ~CState() {}

	const std::string& GetName() const { return mName; }
	void SetName(const std::string& Name) { mName = Name; }

public:
	// ✅ 메서드 체이닝을 위한 Setter 함수들
	// 반환값이 CState* 이므로 계속해서 점(.)이나 화살표(->)로 함수를 이어서 호출할 수 있습니다.

	CState* SetEnter(std::function<void()> func)
	{
		mOnEnter = func;
		return this;
	}

	CState* SetUpdate(std::function<void(FLOAT)> func)
	{
		mOnUpdate = func;
		return this;
	}

	CState* SetExit(std::function<void()> func)
	{
		mOnExit = func;
		return this;
	}
};

// 상태 관리자
class CStateManager
{
private:
	std::map<std::string, CSharedPtr<CState>> mStates;
	CSharedPtr<CState> mCurrentState = nullptr;
	CSharedPtr<CState> mPreviousState = nullptr;

	FLOAT mStateElapsedTime = 0.0f;

public:
	CStateManager() = default;
	~CStateManager() = default;

public:
	// ✅ 핵심 변경: 상태 생성 후 해당 상태의 포인터를 반환합니다.
	CState* CreateState(const std::string& Name);

	// 상태 변경
	void ChangeState(const std::string& Name);

	// 매 프레임 호출
	void Update(FLOAT DeltaTime);

	// 현재 상태 조회
	const std::string& GetCurrentStateName() const;
	const std::string& GetPreviousStateName() const;
	FLOAT GetStateElapsedTime() const { return mStateElapsedTime; }

	// 상태 체크
	bool IsCurrentState(const std::string& Name) const;
	bool HasState(const std::string& Name) const;
};

END