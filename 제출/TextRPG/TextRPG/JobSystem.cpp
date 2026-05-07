#include "pch.h"
#include "JobSystem.h"
#include "CPlayer.h"

JobSystem* JobSystem::m_pInstance = nullptr;



JobSystem::JobSystem()
{

}

JobSystem::~JobSystem()
{

}

void JobSystem::Create()
{
	assert(m_pInstance == nullptr);

	JobSystem::m_pInstance = new JobSystem();
#pragma message("////////////////////////////////// CJobSystem 생성 완료.////////////////////////////////////////////")
}

JobSystem* JobSystem::Get()
{
	assert(m_pInstance != nullptr);

	return JobSystem::m_pInstance;
}

void JobSystem::Delete()
{
	SAFE_DELETE(JobSystem::m_pInstance)
}

void JobSystem::JobCreate(JOB_CREATE _Job)
{
	switch (_Job)
	{
	case JOB_CREATE::WARRIOR:
	{
		m_Player = new CPlayer();
		{
			m_Player->SetName("전사");
			m_Player->SetMaxHp(100);
			m_Player->SetHp(100);
			m_Player->SetArmor(0);
			m_Player->SetAttack(10);
			
		}

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_Player);

		CHECK_DOWNCAST(pPlayer, "pPlayer")

		pPlayer->Set_Player_Level(1);
		pPlayer->Set_Player_MaxExp(100);

		break;
	}
	case JOB_CREATE::THIEF:
	{
		m_Player = new CPlayer();
		{
			m_Player->SetName("도적");
			m_Player->SetMaxHp(50);
			m_Player->SetHp(50);
			m_Player->SetArmor(0);
			m_Player->SetAttack(15);
		}

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_Player);

		CHECK_DOWNCAST(pPlayer, "pPlayer")

		pPlayer->Set_Player_Level(1);
		pPlayer->Set_Player_MaxExp(100);
			
		break;
	}
	case JOB_CREATE::MAGE:
	{
		m_Player = new CPlayer();
		{
			m_Player->SetName("마법사");
			m_Player->SetMaxHp(50);
			m_Player->SetHp(50);
			m_Player->SetArmor(0);
			m_Player->SetAttack(20);
		}

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_Player);

		CHECK_DOWNCAST(pPlayer, "pPlayer")

		pPlayer->Set_Player_Level(1);
		pPlayer->Set_Player_MaxExp(100);

		break;
	}
	case JOB_CREATE::ARCHER:
	{
		m_Player = new CPlayer();
		{
			m_Player->SetName("궁수");
			m_Player->SetMaxHp(70);
			m_Player->SetHp(70);
			m_Player->SetArmor(0);
			m_Player->SetAttack(20);
		}

		CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_Player);

		CHECK_DOWNCAST(pPlayer, "pPlayer")

		pPlayer->Set_Player_Level(1);
		pPlayer->Set_Player_MaxExp(100);
		
		break;
	}
	default:
	{

		break;
	}
	}
}

void JobSystem::CreatePlayer_For_LoadData()
{
	m_Player = new CPlayer();
}

void JobSystem::Show_Info()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_Player);

	if (pPlayer == nullptr)
	{
		MSG_ERR_BOX("플레이어 다운 캐스팅 실패!");
	}

	std::string strWeapon = (pPlayer->m_IsEquip[ATTACK_INDEX] == TRUE)
		? " 🔪 + " + std::to_string(pPlayer->m_PlayerEquip[ATTACK_INDEX].m_iAttack) + " " + pPlayer->m_PlayerEquip[ATTACK_INDEX].m_strName
		: "";
		std::string strArmor = (pPlayer->m_IsEquip[ARMOR_INDEX] == TRUE)
			? " 🛡️ + " + std::to_string(pPlayer->m_PlayerEquip[ARMOR_INDEX].m_iDefense) + " " + pPlayer->m_PlayerEquip[ARMOR_INDEX].m_strName
		: "";

	std::cout << "\n==================[ 👤 캐릭터 정보 ]==================\n\n";
	std::cout << "🆔 이름      : " << m_Player->GetName() << std::endl;
	std::cout << "❤️ 체력      : " << m_Player->GetHp() << " / " << m_Player->GetMaxHp() << std::endl;
	std::cout << "⚔️ 공격력    : " << m_Player->GetAttack() << strWeapon << "\n";
	std::cout << "🛡️ 방어력    : " << m_Player->GetArmor() << strArmor << " " << ANSI_GREEN_TEXT("[ 방어력 1이면, 2 데미지를 흡수]") << std::endl;
	std::cout << "📈 레벨      : " << pPlayer->Get_Player_Level() << std::endl;;
	std::cout << "⭐ 경험치    : " << pPlayer->Get_Player_Current_LevelExp() << " / "
		<< pPlayer->Get_Player_MaxExp() << std::endl;
	std::cout << "\n=====================================================\n\n";

	std::cout << std::endl;
	std::cout << std::endl;
}

void JobSystem::LevelCheckSystem()
{
	CPlayer* pPlayer = dynamic_cast<CPlayer*>(m_Player);

	if (pPlayer == nullptr)
	{
		MSG_ERR_BOX("플레이어 다운 캐스팅 실패!");
	}
	else
	{
		if (pPlayer->Get_Player_Current_LevelExp() >= pPlayer->Get_Player_MaxExp())
		{
			pPlayer->Add_Player_Level(1);

			pPlayer->Get_Player_MaxExp() *= PLAYER_LEVEL_EXP_MULTIPLIER;

			pPlayer->Set_Player_Current_LevelExp(0);

			pPlayer->Add_Player_ATTACK(1);

			std::cout << LOG << pPlayer->GetName() << "이(가) " << pPlayer->Get_Player_Level() << "이 " << "되었습니다!" << std::endl;

		}
	}
}
