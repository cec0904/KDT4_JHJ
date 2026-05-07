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
    m_IsConsoleAllocated = TRUE;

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
        m_IsConsoleAllocated = true; // 콘솔이 할당되었음을 기록
    }

    OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");
    OutputDebugStringW(L"                                                                    Console System Create() Sucess! \r ");
    OutputDebugStringW(L"----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- \r ");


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


