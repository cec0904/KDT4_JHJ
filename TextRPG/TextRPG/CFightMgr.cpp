#include "pch.h"
#include "CFightMgr.h"
#include "JobSystem.h"
#include "MonsterSystem.h"
#include "CConsoleMgr.h"
#include "CMainGame.h"
#include "CInventory.h"

#include "CHunting.h"
#include "CWin.h"
#include "CLose.h"
#include "CDraw.h"

#include "CPlayer.h"
#include "CMonster.h"

CFightMgr* CFightMgr::m_pInstacne = nullptr;

/*
* [데미지 공식]
* 알고리즘: 방어력 기반 피해 흡수
  기본 개념
- 방어력 1당 일정량의 피해를 흡수하도록 설계
- 예: 방어력 1당 2 데미지 흡수 → 방어력 3이면 6 데미지 감소

* int rawDamage = monster->GetAttack();
int defense = player->GetArmor(); // 예: 3
int absorbed = defense * 2;       // 방어력 1당 2 흡수
int finalDamage = rawDamage - absorbed;

if (finalDamage < 1) finalDamage = 1; // 최소 피해 보장
player->GetHp() -= finalDamage;

메모해서 다음에도 써먹자! 항상 노션에 정리!!

*/

void CFightMgr::Fight()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	CHECK_DOWNCAST(pPlayer, "pPlayer")

	CMonster* pMonster = dynamic_cast<CMonster*>(MonsterSystem::Get()->Get_Monster());

	CHECK_DOWNCAST(pMonster, "pMonster")

	INT MonsterAttackDamage = CFightMgr::ComputeDamageAfterDefense(ROLE_TYPE::MONSTER);

	pPlayer->GetHp() -= MonsterAttackDamage;

	// 몬스터는 방어력이 없으니까 그대로!
	pMonster->GetHp() -= pPlayer->GetTakeDamage();

	STD_ENDL;

	std::cout << LOG << pMonster->GetName() << "이(가)"
		<< pPlayer->GetName() << "에게" << " " << MonsterAttackDamage << " "
		<< "데미지를(을)" << " " << "줬습니다!" << std::endl;

	STD_ENDL;

	std::cout << LOG << pPlayer->GetName() << "이(가)"
		<< pMonster->GetName() << "에게" << " " << pPlayer->GetTakeDamage() << " "
		<< "데미지를(을)" << " " << "줬습니다!" << std::endl;

	STD_ENDL;

	
	CConsoleMgr::Get()->Ready_Pause();

	// 무승부 인 경우
	if (MonsterSystem::Get()->Get_Monster()->GetHp() <= 0 && JobSystem::Get()->Get_Player()->GetHp() <= 0)
	{
		CMainGame::Get_Instance().SetGameLogicState(GAME_LOGIC::DRAW);
		CHunting::Get()->SetGameLoop(FALSE);
	}
	// 플레이어가 졌을 때,
	else if (JobSystem::Get()->Get_Player()->GetHp() <= 0)
	{
		CMainGame::Get_Instance().SetGameLogicState(GAME_LOGIC::LOSE);
		CHunting::Get()->SetGameLoop(FALSE);
		
	}
	// 플레이어가 이겼을 때,
	else if (MonsterSystem::Get()->Get_Monster()->GetHp() <= 0)
	{
		CMainGame::Get_Instance().SetGameLogicState(GAME_LOGIC::WIN);
		CHunting::Get()->SetGameLoop(FALSE);

		// 이겼을 때 경험치 수여
		CFightMgr::Get()->GrantMonsterToPlayerForRandomExp();
		CFightMgr::Get()->GrantMinsterToPlayerForRandomGold();
		JobSystem::Get()->LevelCheckSystem();
	}
	
	
}

void CFightMgr::Print_Win()
{
	std::cout << "██╗    ██╗██╗███╗   ██╗		\n";
	std::cout << "██║    ██║██║████╗  ██║	\n";
	std::cout << "██║ █╗ ██║██║██╔██╗ ██║	\n";
	std::cout << "██║███╗██║██║██║╚██╗██	\n";
	std::cout << "╚███╔███╔╝██║██║ ╚████║	\n";
	std::cout << " ╚══╝╚══╝ ╚═╝╚═╝  ╚═══╝	\n";
	std::cout << std::endl;
	std::cout << "           플레이어가 승리했습니다!" << std::endl;


}

void CFightMgr::Print_Lose()
{
	std::cout << "플레이어가 졌습니다." << std::endl;
}

void CFightMgr::Print_Draw()
{
	std::cout << "           무승부 입니다!" << std::endl;

}

void CFightMgr::Setting(const INT& _iType)
{
	switch (_iType)
	{
	case ENUM_CLASS(FIGHT_RESULT::WIN):
	{
		CMainGame::Get_Instance().SetGameLogicState(GAME_LOGIC::VILLAGE);
		CWin::Get()->SetGameLoop(FALSE);

		break;
	}
	case ENUM_CLASS(FIGHT_RESULT::LOSE):
	{
		CMainGame::Get_Instance().SetGameLogicState(GAME_LOGIC::VILLAGE);

		{
			const INT iMaxHp = JobSystem::Get()->Get_Player()->GetMaxHp();

			JobSystem::Get()->Get_Player()->SetHp(iMaxHp);
		}

		CLose::Get()->SetGameLoop(FALSE);

		break;
	}
	case ENUM_CLASS(FIGHT_RESULT::DRAW):
	{
		CMainGame::Get_Instance().SetGameLogicState(GAME_LOGIC::VILLAGE);

		{
			const INT iMaxHp = JobSystem::Get()->Get_Player()->GetMaxHp();

			JobSystem::Get()->Get_Player()->SetHp(iMaxHp);
		}

		CDraw::Get()->SetGameLoop(FALSE);

		break;
	}
	default:
	{
		break;
	}
	}

}

void CFightMgr::GrantMonsterToPlayerForRandomExp()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	CHECK_DOWNCAST(pPlayer, "pPlayer")

	CMonster* pMonster = dynamic_cast<CMonster*>(MonsterSystem::Get()->Get_Monster());

	CHECK_DOWNCAST(pMonster, "pMonster")


	UINT iTempExp = MonsterSystem::Get()->GenerateMonsterExp(pMonster->GetMinExp(), pMonster->GetMaxExp());

	pPlayer->Add_Player_Current_LevelExp(iTempExp);

	std::cout << LOG << iTempExp << "경험치을(를)" << "획득했습니다!" << std::endl;

	iTempExp = 0;
	CConsoleMgr::Get()->Ready_Pause();
	
}

void CFightMgr::GrantMinsterToPlayerForRandomGold()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	CHECK_DOWNCAST(pPlayer, "pPlayer")

	CMonster* pMonster = dynamic_cast<CMonster*>(MonsterSystem::Get()->Get_Monster());

	CHECK_DOWNCAST(pMonster, "pMonster")

	UINT iTempGold = MonsterSystem::Get()->GenaeateMonsterGold(pMonster->GetMinExp(), pMonster->GetMaxExp());

	CInventory::Get()->Add_Player_Inventory_Gold(iTempGold);

	std::cout << LOG << iTempGold << "골드(를)" << "획득했습니다!" << std::endl;

	iTempGold = 0;
	CConsoleMgr::Get()->Ready_Pause();
}

INT& CFightMgr::ComputeDamageAfterDefense(const ROLE_TYPE& _RoleType)
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(JobSystem::Get()->Get_Player());

	CHECK_DOWNCAST(pPlayer, "pPlayer")


	CMonster* pMonster = dynamic_cast<CMonster*>(MonsterSystem::Get()->Get_Monster());

	CHECK_DOWNCAST(pMonster, "pMonster")

	// 기본 데미지 구성 성분
	INT iRawDamage(0);
	INT iDefense(0);
	INT iAbsorbed(0);
	INT iFinalDamage(0);


	if (_RoleType == ROLE_TYPE::MONSTER)
	{
		iRawDamage = (pMonster->GetAttack() );
		iDefense = ( pPlayer->GetTakeDefense() ); // 2
		iAbsorbed = ( iDefense * 2 );
		iFinalDamage = ( iRawDamage - iAbsorbed );

		if (iFinalDamage < 1)
		{
			iFinalDamage = 1;
		}

		return iFinalDamage;
	}
	else if (_RoleType == ROLE_TYPE::PLAYER)
	{
		// 나중에 몬스터 방어력이 있다면 여기서 처리
	}
}

CFightMgr::CFightMgr()
{
	
}

CFightMgr::~CFightMgr()
{

}

void CFightMgr::Create()
{
	assert(CFightMgr::m_pInstacne == nullptr);

	CFightMgr::m_pInstacne = new CFightMgr();

#pragma message("////////////////////////////////// CFightMgr 생성 완료.////////////////////////////////////////////")
}

CFightMgr* CFightMgr::Get()
{
	assert(CFightMgr::m_pInstacne != nullptr);

	return CFightMgr::m_pInstacne;
}

void CFightMgr::Delete()
{
	SAFE_DELETE(CFightMgr::m_pInstacne);
}