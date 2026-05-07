#pragma once
// 추상 클래스이다 라고 명시 즉, 인터페이스이다!
#include "Engine_Defines.h"

BEGIN(Engine)
class CObject abstract
{
public:

protected:
	CObject();
	virtual ~CObject();

	INT m_RefCnt = 0;

	BOOL m_Active = TRUE; // false -> 삭제가 될거다
	BOOL m_Enable = TRUE; // 

public:
	BOOL IsActive()
	{
		return m_Active;
	}

	BOOL IsEnable()
	{
		return m_Enable;
	}

	/// <summary>
	/// Ref카운트를 가져온다.
	/// </summary>
	/// <returns>Ref 카운트 갯수</returns>
	int GetRefCount() const
	{
		return m_RefCnt;
	}

public:
	virtual void AddRef();
	virtual void Release();
	virtual void Destroy();

	void SetEnable(BOOL Enable)
	{
		m_Enable = Enable;
	}
};
END
