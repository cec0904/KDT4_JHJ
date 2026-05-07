#include "pch.h"
#include "CGameEngineConsole.h"


USINGNAMESPACE(Engine)

IMPLEMENT_SINGLETON(CGameEngineConsole)

CGameEngineConsole::CGameEngineConsole()
{

}

CGameEngineConsole::~CGameEngineConsole()
{
    CGameEngineConsole::Free();
}

HRESULT CGameEngineConsole::Initialize()
{

    // 현재 프로세스에 새 콘솔 창을 할당한다.
    if (AllocConsole() == TRUE)
    {
        // 출력 스트림 연결
        FILE* pCout = nullptr;
        freopen_s(&pCout, "CONOUT$", "w", stdout);

        //에러 스트림 연결
        FILE* pCerr = nullptr;
        freopen_s(&pCerr, "CONOUT$", "w", stderr);

        //입력 스트림 연결
        FILE* pCin = nullptr;
        freopen_s(&pCin, "CONIN$", "r", stdin);

        // 스트림 동기화
        // - iostream (std::cout, std::cin)
        // - stdio (printf, scanf) 
        // 를 통기화 한다. 이렇게 하면 출력 순서가 꼬이지않는다.
        std::ios::sync_with_stdio();

        //std::cout << "--- 그래픽 카드 정보 ---" << std::endl;
        m_IsConsoleAllocated = TRUE; // 콘솔이 할당되었음을 기록
    }

    if (m_IsConsoleAllocated == FALSE)
    {
        ERR_MSG_BOX("콘솔 할당에 실패했습니다!");

        return E_FAIL;
    }

    if (FAILED(CGameEngineConsole::SetMenu(false)))
    {
        ERR_MSG_BOX("콘솔 메뉴 설정에 실패헀습니다.");

        return E_FAIL;
    }

    OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
    OutputDebugStringW(L"                                                                    Console System Create() Sucess! \r ");
    OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");


	return S_OK;
}

const HRESULT CGameEngineConsole::SetMenu(const bool IsOn)
{
    //콘솔 창 핸들러 얻어오기 
    HWND ConsoleHwnd = ::GetConsoleWindow();
    bool ConsoleCheckReuslt = false;

    if (false == IsOn)
    {
        // 핸들러를 얻어왔다면,
        if (ConsoleHwnd == nullptr)
        {
            ERR_MSG_BOX("콘솔 핸들러 실패");
        }

        // 콘솔 시스템 메뉴 핸들 얻기
        HMENU hMenu = GetSystemMenu(ConsoleHwnd, FALSE);

        if (nullptr != hMenu)
        {
            // 닫기 메뉴 제거
            ConsoleCheckReuslt = ::DeleteMenu(hMenu, SC_CLOSE, MF_BYCOMMAND);

            if (false == ConsoleCheckReuslt)
            {
                ERR_MSG_BOX("Console DeleteMenu 실패");

                return E_FAIL;
            }

            // 메뉴변경 사항 적용
            ConsoleCheckReuslt = ::DrawMenuBar(ConsoleHwnd);

            if (false == ConsoleCheckReuslt)
            {
                ERR_MSG_BOX("Console DeleteMenu 실패");

                return E_FAIL;
            }
        }
    }

    if (true == IsOn)
    {
        HMENU hMenu = GetSystemMenu(ConsoleHwnd, TRUE);

        if (nullptr == hMenu)
        {
            ERR_MSG_BOX("hMenu가 nullptr 입니다.");

            return E_FAIL;
        }
    }

    return S_OK;
}

void CGameEngineConsole::Free()
{
    if (m_IsConsoleAllocated == TRUE)
    {
        // 1) 리다이렉션된 스트림을 닫아줍니다 (선택 사항이지만 권장).
        // fflush(stdout);
        // fclose(stdout); 

        // 2) 할당된 콘솔을 해제합니다.
        FreeConsole();
        m_IsConsoleAllocated = FALSE;
    }
}

void CGameEngineConsole::SetConsloeAllocate(const BOOL& _isAllocated)
{
    m_IsConsoleAllocated = _isAllocated;
}


