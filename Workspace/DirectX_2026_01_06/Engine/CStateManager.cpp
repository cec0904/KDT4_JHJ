#include "pch.h"
#include "CStateManager.h"

USINGNAMESPACE(Engine)

// 상태를 생성하고 포인터를 반환 (체이닝 시작점을 통해서 가능)
CState* CStateManager::CreateState(const std::string& Name)
{
	// 이미 존재하면 기존 것 반환 (덮어쓰기 방지)
	auto it = mStates.find(Name);
	if (it != mStates.end())
	{
		return it->second;
	}

	CState* newState = new CState();
	newState->SetName(Name);

	// 스마트 포인터로 관리
	mStates[Name] = newState;

	return newState;
}

void CStateManager::ChangeState(const std::string& Name)
{
	// 같은 상태면 무시하고 리턴한다.
	if (mCurrentState && mCurrentState->GetName() == Name)
	{
		return;
	}

	// 같은 상태가 아니라면, 이전 상태를 종료.
	if (mCurrentState && mCurrentState->mOnExit)
	{
		mCurrentState->mOnExit();
	}

	// 상태 교체
	mPreviousState = mCurrentState;

	auto it = mStates.find(Name);

	if (it == mStates.end())
	{
		ERR_MSG_BOX("mState에서 못 찾았습니다. 즉 생성하지 않은 State 입니다!");

		return;
	}

	mCurrentState = it->second;
	mStateElapsedTime = 0.0f;

	// 새 상태 시작
	if (mCurrentState && mCurrentState->mOnEnter)
	{
		mCurrentState->mOnEnter();
	}
}

void CStateManager::Update(FLOAT DeltaTime)
{
	if (!mCurrentState)
	{
		return;
	}

	mStateElapsedTime += DeltaTime;

	if (mCurrentState->mOnUpdate)
	{
		mCurrentState->mOnUpdate(DeltaTime);
	}
}

const std::string& CStateManager::GetCurrentStateName() const
{
	static std::string empty = "None";
	return mCurrentState ? mCurrentState->GetName() : empty;
}

const std::string& CStateManager::GetPreviousStateName() const
{
	static std::string empty = "None";
	return mPreviousState ? mPreviousState->GetName() : empty;
}

bool CStateManager::IsCurrentState(const std::string& Name) const
{
	return mCurrentState && mCurrentState->GetName() == Name;
}

bool CStateManager::HasState(const std::string& Name) const
{
	return mStates.find(Name) != mStates.end();
}