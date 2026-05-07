#include "pch.h"
#include "MonsterSystem.h"
#include "CMonster.h"

MonsterSystem* MonsterSystem::m_pInstance = nullptr;

MonsterSystem::MonsterSystem()
{
}

MonsterSystem::~MonsterSystem()
{
}

void MonsterSystem::Create()
{
	assert(MonsterSystem::m_pInstance == nullptr);

	MonsterSystem::m_pInstance = new MonsterSystem();
#pragma message("////////////////////////////////// MonsterSystem 생성 완료.////////////////////////////////////////////")
}

MonsterSystem* MonsterSystem::Get()
{
	assert(MonsterSystem::m_pInstance != nullptr);

	return MonsterSystem::m_pInstance;
}

void MonsterSystem::Delete()
{
	SAFE_DELETE(MonsterSystem::m_pInstance);
}

HRESULT MonsterSystem::MonsterCreate(const size_t& _MonsterType)
{
	switch (_MonsterType)
	{
	case ENUM_CLASS(MONSTER_TYPE::GOBLIN):
	{
		m_Monster = new CMonster();

		{
			m_Monster->SetName("고블린");
			m_Monster->SetMaxHp(30);
			m_Monster->SetHp(30);
			m_Monster->SetArmor(0);
			m_Monster->SetAttack(5);
			
			CMonster* pMonster = dynamic_cast<CMonster*>(m_Monster);

			CHECK_DOWNCAST(pMonster, "pMonster")

			pMonster->Set_MonsterType(MONSTER_TYPE::GOBLIN);
			pMonster->Set_Monster_Exp(10, 20);
			pMonster->Set_Monster_Gold(50, 100);
			
		}
		break;
	}
	case ENUM_CLASS(MONSTER_TYPE::ICE_GOLEM):
	{
		m_Monster = new CMonster();

		{
			m_Monster->SetName("아이스 골렘");
			m_Monster->SetMaxHp(40);
			m_Monster->SetHp(40);
			m_Monster->SetArmor(0);
			m_Monster->SetAttack(10);

			CMonster* pMonster = dynamic_cast<CMonster*>(m_Monster);

			CHECK_DOWNCAST(pMonster, "pMonster")

			pMonster->Set_MonsterType(MONSTER_TYPE::ICE_GOLEM);
			pMonster->Set_Monster_Exp(20, 30);
			pMonster->Set_Monster_Gold(100, 150);			
		}
		break;
	}
	case ENUM_CLASS(MONSTER_TYPE::UNDEAD_KNIGHT):
	{
		m_Monster = new CMonster();

		{
			m_Monster->SetName("언데드나이트");
			m_Monster->SetMaxHp(50);
			m_Monster->SetHp(50);
			m_Monster->SetArmor(0);
			m_Monster->SetAttack(15);

			CMonster* pMonster = dynamic_cast<CMonster*>(m_Monster);

			CHECK_DOWNCAST(pMonster, "pMonster")
			
			pMonster->Set_MonsterType(MONSTER_TYPE::UNDEAD_KNIGHT);
			pMonster->Set_Monster_Exp(30, 40);
			pMonster->Set_Monster_Gold(100, 200);

		}
		break;
	}
	case ENUM_CLASS(MONSTER_TYPE::DRAGON):
	{
		m_Monster = new CMonster();

		{
			m_Monster->SetName("드래곤");
			m_Monster->SetMaxHp(70);
			m_Monster->SetHp(70);
			m_Monster->SetArmor(0);
			m_Monster->SetAttack(15);

			CMonster* pMonster = dynamic_cast<CMonster*>(m_Monster);

			CHECK_DOWNCAST(pMonster, "pMonster")

			pMonster->Set_MonsterType(MONSTER_TYPE::DRAGON);
			pMonster->Set_Monster_Exp(40, 50);
			pMonster->Set_Monster_Gold(300, 400);

		}
		break;
	}
	default:
	{
		break;
	}
	}

	return S_OK;
}

void MonsterSystem::Show_Info()
{
	std::cout << "================[Monster INFO]===============" << std::endl;
	std::cout << "이름 : " << m_Monster->GetName() << std::endl;
	std::cout << "체력 : " << m_Monster->GetHp() << "/" << m_Monster->GetMaxHp() << std::endl;
	std::cout << "공격력:" << m_Monster->GetAttack() << std::endl;
	std::cout << "================[Monster INFO]===============" << std::endl;

	std::cout << "================[ART]===============" << std::endl;

	CMonster* pMonster = dynamic_cast<CMonster*>(MonsterSystem::Get()->Get_Monster());

	if (pMonster != nullptr)
	{
		MONSTER_TYPE eMonsterType = pMonster->Get_MonsterType();
		switch (eMonsterType)
		{
		case MONSTER_TYPE::GOBLIN:
		{
			MonsterSystem::Ready_GoblinPrint();

			break;
		}
		case MONSTER_TYPE::ICE_GOLEM:
		{
			
			MonsterSystem::Ready_IceGolemPrint();

			break;
		}
		case MONSTER_TYPE::UNDEAD_KNIGHT:
		{
			MonsterSystem::Ready_UndeadPrint();

			break;
		}
		case MONSTER_TYPE::DRAGON:
		{
			MonsterSystem::Ready_DrangonPrint();

			break;
		}
		default:
		{
			MSG_ERR_BOX("엥? 여기 들어오면 안됨!(MonsterSystem::Show_Info)");

			break;
		}
		}
	}
	std::cout << "================[ART]===============" << std::endl;

}

void MonsterSystem::Ready_GoblinPrint()
{
	std::cout << R"(
    ,___,
    (o.o)
   /  V  \
  /|  |  |\.--.
 / |  |  | ( () )
   |  |  |  `--`
   _W__W_
)" << std::endl;
}

void MonsterSystem::Ready_IceGolemPrint()
{
	std::cout << R"(
      _________
    /         /|
   /  _____  / |
  |  |     | | |
  |  | O O | | |
  |  |__^__| | |
  |_________|/
   /  ||||  \
  /__/||||\__\
 /__/      \__\
/_/          \_\
)" << std::endl;
}

void MonsterSystem::Ready_UndeadPrint()
{
	std::cout << R"(
        _____
       /     \
      | () () |
       \  ^  /
        |||||
       /|||||\       _______
      /_|||||_\     /       /|
     | |     | |   /  ___  / |
     | | RIP | |  |  |   | | |
     | |_____| |  |  | x | | |
     |_________|  |__|___|_|_|
      /  |||  \     / ||| \ 
     /__/|||__\   /_/|||_\_\
    /__/     \__\ /_/     \_\
   /_/         \_\_|       |_|
   ||           |||       |||
   ||___________|||_______|||
  (__)         (___)     (___)
)" << std::endl;
}

void MonsterSystem::Ready_DrangonPrint()
{
	std::cout << R"(
               __====-_  _-====__
          _--^^^#####//      \\#####^^^--_
       _-^##########// (    ) \\##########^-_
      -############//  |\^^/|  \\############-
    _/############//   (@::@)   \\############\_
   /#############((     \\//     ))#############\
  -###############\\    (oo)    //###############-
 -#################\\  / UUU \  //#################-
-###################\\/  (_)  \//###################-
_#/|##########/\######(  /|\  )######/\##########|\#_
|/ |#/\#/\#/\/  \#/\##\  |||  /##/\#/  \/\#/\#/\| \
`  |/  V  V  `   V  \#\| ||| |/#/  V   '  V  V  \|  '
   `   `  `      `   / | ||| | \   '      '  '   '
                    (  | ||| |  )
                   __\ | ||| | /__
                  (vvv(VVV)(VVV)vvv)
)" << std::endl;
}