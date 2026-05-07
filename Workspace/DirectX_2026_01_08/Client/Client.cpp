#include "pch.h"
#include "framework.h"

#include "Client.h"
#include <Client/CGameManager.h>

#if defined(_DEBUG)
// Engine SDK
#pragma comment(lib, "../Bin/Engine_d.lib")
#else
#pragma comment(lib, "../Bin/Engine.lib")
#endif

#include <ShellScalingApi.h>
#pragma comment(lib, "Shcore.lib")

#define MAX_LOADSTRING 100

// 전역 변수:
#pragma region 인스턴스에 대해서
/*
* 윈도우가 여러 프로그램들을 백 그라운드에서 실행시키고 있는데, 각 프로그램들을 식별하기 위한 번호가
* "hInst"이다. 즉, 프로그램의 아이디이다.
* 
* "H" 접두어가 붙어있으면, Handle이라고 부른다.
* 핸들은 포인터와 비슷한 개념이다.
*/
#pragma endregion 인스턴스에 대해서

FLOAT g_main_scale;
HINSTANCE g_hInst;                                // 현재 인스턴스입니다.
WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.
HWND g_hWnd;
WINDOW_DESC g_WinDesc = {};

// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    Engine::CMemoryDebuger::MemoryLeackCheck();

    std::random_device rd;
    ULONGLONG Seed = GetRandomSeed(rd);
    UINT CRandSeed = GetCRandomSeed(Seed);
    Engine::CGameEngineRandom::MainRandom.SetSeed(Seed);

    Engine::CGameEngineRandom::MainRandom.SetCRandomSeed(CRandSeed);
   

    /// <summery>
    /// ImGui 값 초기화 기본 설정
    /// </summery>
    if (FAILED(Engine::CImGui::Get_Instance()->ImGUI_Configure()))
    {
        ERR_MSG_BOX("ImGui 값 초기화를 실패했습니다.");
    }

    /// <summery>
    /// 스케일 받아오는 것.(폰트 크기)
    /// </summery>
    // 이거 쓸일이 없긴 한데 ImGui 예제 코드 보니까 쓸일이 있던 것 같은데 그떄 함 없앨 지 다시 보자.
    g_main_scale = CImGui::Get_Instance()->GetMain_Scale();

    // 전역 문자열을 초기화합니다.
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_CLIENT, szWindowClass, MAX_LOADSTRING);

    MyRegisterClass(hInstance);

    // 애플리케이션 초기화를 수행합니다:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));
    // 메시지를 전달 받기 위한 구조체
    MSG msg;
    msg.message = WM_NULL;
   
#pragma region 기본 메시지 루프에 대해서
    // 기본 메시지 루프입니다:
    // GetMessage : 윈도우 메시지 큐의 메시지를 얻어오는 함수이다.
    // 대기하고 있다가  메시지가 들어왔으면, msg 구조체에다가 담아준다.
    //while (GetMessage(&msg, nullptr, 0, 0))
    // 메시지큐가 비어있을 경우 바로 빠져나오면서 0을 반환하면서,
    // 그러다가 메시지가 있으면, 처리한다.
#pragma endregion 메시지 루프
    ZeroMemory(&g_WinDesc, sizeof(WINDOW_DESC));


    g_WinDesc.m_iWinSizeX = Client::g_iWinSizeX;
    g_WinDesc.m_iWinSizeY = Client::g_iWinSizeY;
    g_WinDesc.m_hWnd = g_hWnd;
    g_WinDesc.m_hInst = g_hInst;
    g_WinDesc.m_hDC = GetDC(g_hWnd);
    g_WinDesc.m_WindowMode = TRUE;
    g_WinDesc.m_MainScale = g_main_scale;
    

    if (FAILED(Client::CGameManager::Get_Instance()->Initialize(g_WinDesc)))
    {
        ERR_MSG_BOX("초기화에 실패했습니다!");
    }

    // 루프 돌리고
    while (true)
    {
        // ESC 누를 경우
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
           /* if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                msg.message = WM_QUIT;
            }*/

            // 윈도우 "WM_QUIT" 받았다면,
            if (WM_QUIT == msg.message)
            {
                // 루프 탈출
                break;
            }

            // 단축키를 설정하지 않은 경우의 메시지가 들어온다.
            // FLASE
            if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
            {
                // 키보드 입력 메시지를 문자 메시지로 변환
                TranslateMessage(&msg);

                // 메시지를 윈도우 프로시저로 메시지를 전달한다.
                DispatchMessage(&msg);
            }
        }
        else
        {
            // 게임 로직
            Client::CGameManager::Get_Instance()->Logic();   
        }
    }

    return (int) msg.wParam;    
}

#pragma region MyRegisterClass
/*
* 어떤 모양을 가지고 있을 것인지, 화면 바탕색은 어떻게 구성될 것 인지,
* 커서 모양은 어떻게 할 것인지 등록해주는 것이다.
*/
#pragma endregion 윈도우 클래스
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    // 윈도우 클래스 구조체의 크기를 나타낸다.
    wcex.cbSize = sizeof(WNDCLASSEX);

    // 01. 윈도우 클래스의 스타일 지정
    
    // CS_HREDRAW : 윈도우의 가로 크기가 변경되었을 때, 다시 그린다는 매크로
    // CS_VREDRAW : 윈도우의 세로 크기가 변경되었을 때, 다시 그린다는 매크로
    wcex.style          = CS_HREDRAW | CS_VREDRAW;

    // Message를 처리하는 함수의 포인터이다.
    wcex.lpfnWndProc    = WndProc;

    // 윈도우 클래스에 대한 추가 메모리를 지정(필요 없음)
    wcex.cbClsExtra     = 0;
    // 윈도우 인스턴스에 대한 추가 메모리를 지정 (필요 없음)
    wcex.cbWndExtra     = 0;

    // 운영체제에서 부여해준 HINSTANCE를 지정해준다.
    wcex.hInstance      = hInstance;

    // 아이콘을 지정한다.
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT));

    // 커서 모양을 지정해준다.
    //wcex.hCursor        = LoadCursor(nullptr, IDC_CROSS);
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);

    // 클라우트 영역의 백 그라운드를 바꿔준다.
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    
    // 윈도우 메뉴를 지정해준다.
    //wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_CLIENT);
    wcex.lpszMenuName   = 0;

    // 윈도우 클래스의 이름을 지정한다.
    wcex.lpszClassName  = szWindowClass;

    // 왼쪽 타이틀 아이콘을 의미한다.
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    // 이러한 정보들을 등록한다.
    return RegisterClassExW(&wcex);
}

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
    g_hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.
   
   // 바로 CreateWindowW에다가 TEXT() 매크로를 이용하여, 타이틀의 이름을 바꿀 수도 있지만,
   // 01. 첫 번쨰 매개변수 복사 당할 Dest
   // 02. 복사 당할 Dest의 문자열 사이즈
   
   errno_t errText = wcsncpy_s(szTitle, _ARRAYSIZE(szTitle), TEXT("CupHead"), _ARRAYSIZE(TEXT("CupHead")));

   if (errText != 0)
   {
       assert(0);
   }

   RECT rcWindowed = {0, 0, Client::g_iWinSizeX, Client::g_iWinSizeY};

   AdjustWindowRect(&rcWindowed, WS_OVERLAPPEDWINDOW, FALSE);

   HWND hWnd = CreateWindowW(
       // 01. 윈도우 클래스 이름
       szWindowClass 
       // 타이틀 이름
       , szTitle
       // 윈도우 창 모양
       , WS_OVERLAPPEDWINDOW
       // 창이 뜰 윈도우 좌표를 지정한다. x, y
       , 0, 0
       // 윈도우 창의 가로
       //, (INT)( (rcWindowed.right - rcWindowed.left) * g_main_scale)
       , (INT)( (rcWindowed.right - rcWindowed.left))
       // 세로 크기
       //, (INT)( (rcWindowed.bottom - rcWindowed.top) * g_main_scale)
       , (INT)( (rcWindowed.bottom - rcWindowed.top))
       , nullptr
       , nullptr
       , hInstance
       , nullptr);

   SetMenu(hWnd, NULL);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   g_hWnd = hWnd;

   return TRUE;
}

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	// ImGui에게 먼저 메시지 전달
	if (Engine::CImGui::Get_Instance()->ImGUI_WndProcHandler(hWnd, message, wParam, lParam))
	{
		return true;
	}

	switch (message)
	{
	case WM_SYSCOMMAND:
	{
		if ((wParam & 0xfff0) == SC_KEYMENU)
			return 0;
		break;
	}

	case WM_DESTROY:
	{
		::PostQuitMessage(0);
		return 0;
	}
	}

	return ::DefWindowProcW(hWnd, message, wParam, lParam);
}

