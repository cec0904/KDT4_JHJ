#pragma once
#include <string>
#include <Engine/CTransformCBuffer.h>

BEGIN(Client)
class CGameManager final
{
	DECLARE_SINGLETON(CGameManager)

private:
	


private:
	CGameManager();
	virtual ~CGameManager();

public:
	HRESULT Initialize(const WINDOW_DESC& _WindowDesc);
	void Logic();
	HRESULT Input(FLOAT _fDeltaTime);
	HRESULT Update(FLOAT _fDeltaTime);
	HRESULT Collision(FLOAT _fDeltaTime);
	HRESULT Render(FLOAT _fDeltaTime);
	void Free();

private:

public:
	WINDOW_DESC& Get_WinDesc()
	{
		return m_Desc;
	}

	void Set_WinDesc(const WINDOW_DESC& _WindowDesc)
	{
		ZeroMemory(&m_Desc, sizeof(WINDOW_DESC));

		m_Desc.m_hDC = _WindowDesc.m_hDC;
		m_Desc.m_hInst = _WindowDesc.m_hInst;
		m_Desc.m_hWnd = _WindowDesc.m_hWnd;
		m_Desc.m_iWinSizeX = _WindowDesc.m_iWinSizeX;
		m_Desc.m_iWinSizeY = _WindowDesc.m_iWinSizeY;
		m_Desc.m_WindowMode = _WindowDesc.m_WindowMode;
	}

	HRESULT View_ApplicationRender(const bool bPinned);

private:
	WINDOW_DESC m_Desc;
	bool show_demo_window = false;
	_float4 mClearColor = { 0.0f, 0.0f, 0.3f, 1.0f };

private:
	
};
END
