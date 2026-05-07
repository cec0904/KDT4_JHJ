#include "pch.h"

// ImGui 메모링 디버깅 new 겹쳐서 설정 
#ifdef new
#undef new
#endif

#include "EngineSDK/ImGui/imgui.h"
#include "EngineSDK/ImGui/imgui_impl_dx11.h"
#include "EngineSDK/ImGui/imgui_impl_win32.h"

#include "CImGui.h"
#include "CDevice.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

USINGNAMESPACE(Engine)
IMPLEMENT_SINGLETON(CImGui)

Engine::CImGui::CImGui()
{

}

Engine::CImGui::~CImGui()
{
	ImGUI_Shutdown();
}

HRESULT CImGui::ImGUI_Configure()
{
	ImGui_ImplWin32_EnableDpiAwareness();
	mMain_Scale = ImGui_ImplWin32_GetDpiScaleForMonitor(::MonitorFromPoint(POINT{ 0, 0 }, MONITOR_DEFAULTTOPRIMARY));

	if (0.0f >= mMain_Scale)
	{
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CImGui::Initialize(HWND _hwnd)
{

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

	ImGui::StyleColorsDark();
	
	ImGui::GetStyle().ScaleAllSizes(mMain_Scale);
	ImGui::GetStyle().FontScaleDpi = mMain_Scale;
	ImGui::GetIO().ConfigDpiScaleFonts = true;        
	ImGui::GetIO().ConfigDpiScaleViewports = true;


	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		ImGui::GetStyle().WindowRounding = 0.0f;
		ImGui::GetStyle().Colors[ImGuiCol_WindowBg].w = 1.0f;
	}

	ID3D11Device* pd3dDevice(DEVICE);
	ID3D11DeviceContext* pd3dDeviceContext(CONTEXT);

	if (!pd3dDevice || !pd3dDeviceContext)
	{
		ERR_MSG_BOX("CDevice가 초기화되지 않았습니다!");

		ImGui::DestroyContext();

		return E_FAIL;
	}

	if (!ImGui_ImplWin32_Init(_hwnd))
	{
		ERR_MSG_BOX("ImGui Win32 초기화 실패");

		ImGui::DestroyContext();

		return E_FAIL;
	}

	if (!ImGui_ImplDX11_Init(pd3dDevice, pd3dDeviceContext))
	{
		ERR_MSG_BOX("ImGui DirectX11 초기화 실패");

		ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();

		return E_FAIL;
	}

	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
	OutputDebugStringW(L"                                                                    [CImGui] ImGui Docking Version Initialize Success!\r ");
	OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");

#if defined(_DEBUG)
	mbIsImGui = TRUE;
#else
	mbIsImGui = FALSE;
#endif

	

	return S_OK;
}

void CImGui::ImGUI_NewFrame()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

HRESULT CImGui::ImGUI_Render(float DeltaTime)
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		ImGui::UpdatePlatformWindows();
		ImGui::RenderPlatformWindowsDefault();
		CDevice::Get_Instance()->SetTarget();
	}

	return S_OK;
}

void CImGui::ImGUI_Shutdown()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
}

LRESULT CImGui::ImGUI_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	return ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam);
}