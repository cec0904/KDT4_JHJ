#include "pch.h"
#include "CMainGame.h"

#include "TimeMgr.h"
#include "CConsoleMgr.h"

#include "CMainMenu.h"
#include "CJobSelect.h"
#include "CVillage.h"
#include "CMonsterSelect.h"
#include "CMonsterCreate.h"
#include "CHunting.h"
#include "CWin.h"
#include "CLose.h"
#include "CDraw.h"
#include "CShop.h"
#include "CChurch.h"
#include "CInventory.h"
#include "CFileSave.h"
#include "CFileLoad.h"

#include "JobSystem.h"
#include "MonsterSystem.h"
#include "CFightMgr.h"

CMainGame CMainGame::m_pInstance;

CMainGame::CMainGame()
{
	// 콘솔 창  종료이벤트가 발생했을 때 호출 될 콜백 함수 등록 부분 || TRUE는 등록하겠다는 의미, FALSE는 해당 핸들러 제거
	SetConsoleCtrlHandler(CMainGame::ConsoleEventHandler, TRUE);
}

CMainGame::~CMainGame()
{
	CMainGame::Free();
}

// 콜백 함수 핸들러
BOOL __stdcall CMainGame::ConsoleEventHandler(DWORD _dwMessage)
{
	// 메시지가 CTRL_CLOSE_EVENT야?
	if (_dwMessage == CTRL_CLOSE_EVENT)
	{
		// 소멸자 호출
		CMainGame::Get_Instance().~CMainGame();

		// 제대로 일로 왔으니 TRUE 반환
		return TRUE;
	}

	// 아니라면 FALSE
	return FALSE;
}

HRESULT CMainGame::Initialize()
{
	TimeMgr::Create();
	CConsoleMgr::Create();

	CMainGame::SetGameLoop(TRUE);
	CMainGame::SetGameLogicState(GAME_LOGIC::MAIN_MENU);
	CMainMenu::Create();

	CFileSave::Create();
	CFileLoad::Create();


	CJobSelect::Create();
	JobSystem::Create();
	MonsterSystem::Create();
	CVillage::Create();
	CMonsterSelect::Create();
	CMonsterCreate::Create();
	CHunting::Create();
	CWin::Create();
	CLose::Create();
	CDraw::Create();
	CShop::Create();
	CChurch::Create();
	CInventory::Create();
			
	CFightMgr::Create();

	CShop::Get()->Setting();


	return S_OK;
}

void CMainGame::Run()
{
	if (FAILED(CMainGame::Initialize()))
	{
		MSG_ERR_BOX("초기화 실패!");
	}

	while (m_bIsGameLoop == TRUE)
	{
		TimeMgr::Get()->Ready_Srand_Init();

		switch (m_eGameLogicState)
		{
		case GAME_LOGIC::MAIN_MENU:
		{
			CMainMenu::Get()->SetGameLoop(TRUE);
			
			while (CMainMenu::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CMainMenu::Get()->Ready_Print_Title();
				CMainMenu::Get()->PrintDesc();

				if (CMainMenu::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					CMainMenu::Get()->SetGameLoop(FALSE);
				}
			}
			break;
		}
		case GAME_LOGIC::JOB_SELECT:
		{
			CJobSelect::Get()->SetGameLoop(TRUE);

			while (CJobSelect::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CJobSelect::Get()->PrintDesc();

				if (CJobSelect::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					CJobSelect::Get()->SetGameLoop(FALSE);
				}
			}
			break;
		}
		case GAME_LOGIC::JOB_CREATE:
		{
			int m_iJobSelect = m_iInput;

			switch (m_iJobSelect)
			{
				case ENUM_CLASS(JOB_CREATE::WARRIOR):
				{
					JobSystem::Get()->JobCreate(JOB_CREATE::WARRIOR);
					CMainGame::SetGameLogicState(GAME_LOGIC::VILLAGE);
					break;
				}
				case ENUM_CLASS(JOB_CREATE::THIEF):
				{
					JobSystem::Get()->JobCreate(JOB_CREATE::THIEF);
					CMainGame::SetGameLogicState(GAME_LOGIC::VILLAGE);
					break;
				}
				case ENUM_CLASS(JOB_CREATE::MAGE):
				{
					JobSystem::Get()->JobCreate(JOB_CREATE::MAGE);
					CMainGame::SetGameLogicState(GAME_LOGIC::VILLAGE);
					break;
				}
				case ENUM_CLASS(JOB_CREATE::ARCHER):
				{
					JobSystem::Get()->JobCreate(JOB_CREATE::ARCHER);
					CMainGame::SetGameLogicState(GAME_LOGIC::VILLAGE);
					break;
				}
				default:
				{

					break;
				}
			}

			break;
		}
		case GAME_LOGIC::VILLAGE:
		{
			CVillage::Get()->SetGameLoop(TRUE);
			while (CVillage::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();

				JobSystem::Get()->Show_Info();
				CVillage::Get()->PrintDesc();

				if (CVillage::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					CVillage::Get()->SetGameLoop(FALSE);
				}
			}
			
			break;
		}
		case GAME_LOGIC::MONSTER_SELECT:
		{
			CMonsterSelect::Get()->SetGameLoop(TRUE);

			while (CMonsterSelect::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();

				CMonsterSelect::Get()->PrintDesc();

				if (CMonsterSelect::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					CMonsterSelect::Get()->SetGameLoop(FALSE);
				}
			}
			break;
		}
		case GAME_LOGIC::MONSTER_CREATE:
		{
			CMonsterCreate::Get()->SetGameLoop(TRUE);
			while (CMonsterCreate::Get()->GetGameLoop() == TRUE)
			{
				if (FAILED(MonsterSystem::Get()->MonsterCreate(CMainGame::m_iInput)))
				{
					MSG_ERR_BOX("잘못된 값이 들어왔습니다!");
				}
				else
				{
					CMainGame::m_eGameLogicState = GAME_LOGIC::HUNTING;
					CMonsterCreate::Get()->SetGameLoop(FALSE);
				}
			}
			break;
		}
		case GAME_LOGIC::HUNTING:
		{
			CHunting::Get()->SetGameLoop(TRUE);
			while (CHunting::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				MonsterSystem::Get()->Show_Info();
				JobSystem::Get()->Show_Info();

				CHunting::Get()->PrintDesc();

				if (CHunting::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					if (CMainGame::Get_Instance().m_iInput == ENUM_CLASS(FIGHT::GO_FIGHT))
					{
						CFightMgr::Get()->Fight();
						continue;
					}

					CHunting::Get()->SetGameLoop(FALSE);
				}
			}
			break;
		}
		case GAME_LOGIC::CHURCH:
		{
			INT iTempMaxHp = JobSystem::Get()->Get_Player()->GetMaxHp();
			CChurch::Get()->SetGameLoop(TRUE);

			while (CChurch::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();

				if (JobSystem::Get()->Get_Player()->GetHp() >= iTempMaxHp)
				{
					CChurch::Get()->PrintDesc();

					CConsoleMgr::Get()->Ready_Pause();
					
					CMainGame::m_eGameLogicState = GAME_LOGIC::VILLAGE;

					CChurch::Get()->SetGameLoop(FALSE);
				}
				else
				{
					JobSystem::Get()->Get_Player()->SetHp(iTempMaxHp);

					CConsoleMgr::Get()->Ready_Show_Londing_Animation("교회에서 치료중");

					CMainGame::m_eGameLogicState = GAME_LOGIC::VILLAGE;

					CChurch::Get()->SetGameLoop(FALSE);
				}
			}
			break;
		}
		case GAME_LOGIC::INVENTORY:
		{
			CInventory::Get()->SetGameLoop(TRUE);
			while (CInventory::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CInventory::Get()->PrintDesc();

				if (CInventory::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					CInventory::Get()->SetGameLoop(FALSE);
				}
				
			}
			break;
		}
		case GAME_LOGIC::SHOP:
		{
			CShop::Get()->SetGameLoop(TRUE);
			while (CShop::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CShop::Get()->PrintDesc();

				if (CShop::Get()->InputCheck() == FALSE)
				{
					continue;
				}
				else
				{
					CShop::Get()->SetGameLoop(FALSE);
				}
			}

			break;
		}
		case GAME_LOGIC::WIN:
		{
			// 여기 구현
			CWin::Get()->SetGameLoop(TRUE);

			while (CWin::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CFightMgr::Get()->Print_Win();

				CFightMgr::Get()->Setting(ENUM_CLASS(FIGHT_RESULT::WIN));

				CConsoleMgr::Get()->Ready_Pause();
			}
			break;
		}
		case GAME_LOGIC::LOSE:
		{
			// 여기 구현
			CLose::Get()->SetGameLoop(TRUE);

			while (CLose::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CFightMgr::Get()->Print_Lose();

				CFightMgr::Get()->Setting(ENUM_CLASS(FIGHT_RESULT::LOSE));

				CConsoleMgr::Get()->Ready_Pause();
			}
			break;
		}
		case GAME_LOGIC::DRAW:
		{
			CDraw::Get()->SetGameLoop(TRUE);

			while (CDraw::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				CFightMgr::Get()->Print_Draw();

				CFightMgr::Get()->Setting(ENUM_CLASS(FIGHT_RESULT::DRAW));

				CConsoleMgr::Get()->Ready_Pause();
			}
			break;
		}
		case GAME_LOGIC::PLAYER_SAVE_DATA:
		{
			CFileSave::Get()->SetGameLoop(TRUE);

			while (CFileSave::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();
				
				CFileSave::Get()->Ready_PlayerDataToStruct();
				
				CConsoleMgr::Get()->Ready_Show_Londing_Animation("파일 저장중");

				CFileSave::Get()->PrintDesc();
			
				CConsoleMgr::Get()->Ready_Pause();

				CMainGame::m_eGameLogicState = GAME_LOGIC::VILLAGE;

				CFileSave::Get()->SetGameLoop(FALSE);
			}
			break;
		}
		case GAME_LOGIC::PLAYER_LOAD_DATA:
		{
			CFileLoad::Get()->SetGameLoop(TRUE);

			while (CFileLoad::Get()->GetGameLoop() == TRUE)
			{
				CConsoleMgr::Get()->Ready_Clear();

				JobSystem::Get()->CreatePlayer_For_LoadData();
				if (CFileLoad::Get()->LoadDataAndToPlayer() == TRUE)
				{
					CConsoleMgr::Get()->Ready_Show_Londing_Animation("불러오는 중");
					CMainGame::SetGameLogicState(GAME_LOGIC::VILLAGE);

					CFileLoad::Get()->SetGameLoop(FALSE);
				}
				else
				{
					CMainGame::SetGameLogicState(GAME_LOGIC::MAIN_MENU);

					CFileLoad::Get()->PrintDesc();
					CConsoleMgr::Get()->Ready_Pause();
					CFileLoad::Get()->SetGameLoop(FALSE);
				}
			}

			break;
		}

		case GAME_LOGIC::PROGRAM_EXIT:
		{
			CMainGame::SetGameLoop(FALSE);

			break;
		}
		default:
		{
			
			break;
		}
		}
	}
}

void CMainGame::Free()
{
	TimeMgr::Delete();
	CConsoleMgr::Delete();
	CMainMenu::Delete();

	CFileSave::Delete();
	CFileLoad::Delete();

	CJobSelect::Delete();
	JobSystem::Delete();
	MonsterSystem::Delete();
	CVillage::Delete();
	CMonsterSelect::Delete();
	CMonsterCreate::Delete();
	CHunting::Delete();
	CWin::Delete();
	CLose::Delete();
	CFightMgr::Delete();
	CDraw::Delete();
	CShop::Delete();
	CChurch::Delete();
	CInventory::Delete();
}