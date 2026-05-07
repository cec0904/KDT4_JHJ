#include "pch.h"
#include "CGameManager.h"

int main()
{
#ifdef _DEBUG
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
#endif // _DEBUG

    //CGameManager MainGame;
    //MainGame.GameRun();

	CGameManager::Create();
	CGameManager::Get()->GameRun();
	CGameManager::Delete();

    return 0;
}
