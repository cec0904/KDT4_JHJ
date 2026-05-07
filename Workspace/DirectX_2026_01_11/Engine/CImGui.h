#pragma once

/// <summary>
/// 전방 선언!
/// </summary>
struct ImGuiIO;
struct ImGuiStyle;

BEGIN(Engine)

class CImGui
{
	DECLARE_SINGLETON(CImGui)

private:
	FLOAT mMain_Scale = 0.0f;
	BOOL mbIsImGui = FALSE;
private:
	CImGui();
	virtual ~CImGui();

public:
	HRESULT		ImGUI_Configure();

	HRESULT		Initialize(HWND _hwnd);

	void		ImGUI_NewFrame();
	HRESULT		ImGUI_Render(float DeltaTime);
	void		ImGUI_Shutdown();

	LRESULT ImGUI_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

public:
	const FLOAT& GetMain_Scale() const
	{
		return mMain_Scale;
	}

	void SetRunImGui(const BOOL& _IsRun)
	{
		mbIsImGui = _IsRun;
	}

	const BOOL GetRunImGui() const
	{
		return mbIsImGui;
	}

	

};
END

