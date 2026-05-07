#include "pch.h"
#include "CMainGame.h"

int main()
{
    _CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);

    CMainGame::Get_Instance().Run();


    return 0;
}
