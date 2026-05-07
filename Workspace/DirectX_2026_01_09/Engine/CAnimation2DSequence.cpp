#include "pch.h"
#include "CAnimation2DSequence.h"
#include "CAnimation2D.h"
#include "CAnimation2DData.h"

USINGNAMESPACE(Engine)

CAnimation2DSequence::CAnimation2DSequence()
{
}

CAnimation2DSequence::CAnimation2DSequence(const CAnimation2DSequence& Anim)
{
	//얕은복사 
	*this = Anim;

	mNotifyList.clear();
}

CAnimation2DSequence::~CAnimation2DSequence()
{
	size_t	Size = mNotifyList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		SAFE_DELETE(mNotifyList[i]);
	}
}


bool CAnimation2DSequence::IsEnd() const
{
	if (mLoop)
	{
		return false; // 루프 애니메이션은 끝나지 않음
	}

	// 역재생이 아닐 때: 마지막 프레임에 도달했는지 확인
	if (!mReverse && mFrame >= mAsset->GetFrameCount() - 1)
	{
		return true;
	}
	// 역재생일 때: 첫 프레임에 도달했는지 확인
	else if (mReverse && mFrame <= 0)
	{
		return true;
	}

	return false;
}



bool CAnimation2DSequence::IsJustFinished() const
{
	return mJustFinished;
}



const std::string& CAnimation2DSequence::GetName() const
{
	return mAsset->GetName();
}

void CAnimation2DSequence::SetAsset(class CAnimation2DData* Asset)
{
	mAsset = Asset;

	// 1프레임이 변경되어야 하는 시간 설정
	// mPlayTime이 1초이고 프레임이 10프레임이면
	// 1프레임이 변경되어야 하는 시간은 0.1초가 된다.
	mFrameTime = mPlayTime / mAsset->GetFrameCount();

}

void CAnimation2DSequence::SetPlayTime(float PlayTime)
{
	mPlayTime = PlayTime;

	if (mAsset)
	{
		mFrameTime = mPlayTime / mAsset->GetFrameCount();
	}
}

//void CAnimation2DSequence::Update(float DeltaTime)
//{
//	// 프레임 업데이트 전에 이전 프레임 저장
//	mPreviousFrame = mFrame;
//
//	//프레임 계싼을 해줄것이다.
//	mTime += DeltaTime * mPlayRate;
//
//	if (mTime >= mFrameTime)
//	{
//		mTime -= mFrameTime;
//
//		//역재생 
//		if (mReverse)
//		{
//			--mFrame;
//
//			if (mFrame < 0)
//			{
//				// 마지막 프레임이였네?
//				// EndFunction이 허용되었어있고 함수가 바인드 되어있니?
//				if (mEndFunctionEnable && mEndFunction)
//				{
//					mEndFunctionEnable = false;
//					mEndFunction();
//				}
//
//				if (mLoop)
//				{
//					mEndFunctionEnable = true;
//					mFrame = mAsset->GetFrameCount() - 1;
//				}
//				else
//				{
//					mFrame = 0;
//				}
//			}
//		}
//		else //정상재생
//		{
//			++mFrame;
//
//			if (mFrame == mAsset->GetFrameCount())
//			{
//				if (mEndFunction && mEndFunctionEnable)
//				{
//					mEndFunctionEnable = false;
//					mEndFunction();
//				}
//
//				if (mLoop)
//				{
//					mEndFunctionEnable = true;
//					mFrame = 0;
//				}
//				else
//				{
//					//마지막 이미지 반복재생
//					//언제? 루프가 아닐때
//					mFrame = mAsset->GetFrameCount() - 1;
//				}
//			}
//		}
//		// 계산한 mFrame 을가지고 현재 실행시켜줄 노티파이가 있는가? 
//		CallNotify();
//	}
//}

void CAnimation2DSequence::Update(float DeltaTime)
{
	// 1. 매 프레임 초기화 (이번 프레임에 끝난게 아니라면 false여야 함)
	mJustFinished = false;

	// 프레임 업데이트 전에 이전 프레임 저장
	mPreviousFrame = mFrame;

	//프레임 계싼을 해줄것이다.
	mTime += DeltaTime * mPlayRate;

	if (mTime >= mFrameTime)
	{
		mTime -= mFrameTime;

		//역재생 
		if (mReverse)
		{
			--mFrame;

			if (mFrame < 0)
			{
				// 2. 종료 조건 만족 시 플래그 True
				mJustFinished = true;

				// 마지막 프레임이였네?
				// EndFunction이 허용되었어있고 함수가 바인드 되어있니?
				if (mEndFunctionEnable && mEndFunction)
				{
					mEndFunctionEnable = false;
					mEndFunction();
				}

				if (mLoop)
				{
					mEndFunctionEnable = true;
					mFrame = mAsset->GetFrameCount() - 1;
					CallNotify();
				}
				else
				{
					mFrame = 0;
				}
			}
			else
			{
				CallNotify();
			}
		}
		else //정상재생
		{
			++mFrame;

			if (mFrame == mAsset->GetFrameCount())
			{
				// 2. 종료 조건 만족 시 플래그 True
				mJustFinished = true;

				if (mEndFunction && mEndFunctionEnable)
				{
					mEndFunctionEnable = false;
					mEndFunction();
				}

				if (mLoop)
				{
					mEndFunctionEnable = true;
					mFrame = 0;
					CallNotify();
				}
				else
				{
					mFrame = mAsset->GetFrameCount() - 1;
				}
			}
			else
			{
				CallNotify();
			}
		}
	}
}

CAnimation2DSequence* CAnimation2DSequence::Clone()
{
	return new CAnimation2DSequence(*this);
}

void CAnimation2DSequence::CallNotify()
{
	size_t Size = mNotifyList.size();

	for (size_t i = 0; i < Size; ++i)
	{
		if (mNotifyList[i]->Frame == mFrame)	//헤당 프레임때 
		{
			if (mNotifyList[i]->Function)	//함수포인터가 있으면 
			{
				mNotifyList[i]->Function();	//함수 실행
			}
		}
	}
}