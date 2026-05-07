#include "pch.h"

const int STR_SIZE = 1024;
const int MONSTER_COUNT = 10;

//"Goblin,Orc,Dragon,Skeleton,Zombie,Troll,Vampire,Ghost,Hydra,Slime";
//해당 문자열 분리해서 
// 배열에 넣고
//cin 입력시 해당 몬스터문자열이 있는지 여부 출력 

char MonsterList[] = "Goblin,Orc,Dragon,Skeleton,Zombie,Troll,Vampire,Ghost,Hydra,Slime";

int  iMonsterCount = 0;

char* pContext = nullptr;
char* pToken = nullptr;

char arrMonster[MONSTER_COUNT][STR_SIZE] = {};

char strSerach[STR_SIZE];

int main()
{
	// 결국 _Inout_opt_, _In_, _Inout
	pToken = strtok_s(MonsterList, ",", &pContext);

	while (pToken != nullptr && iMonsterCount < MONSTER_COUNT)
	{
		// 현재 (몬스터 이름)을 배열에 저장
		strcpy_s(arrMonster[iMonsterCount], sizeof(arrMonster[iMonsterCount]), pToken);
		iMonsterCount++;

		// 확인용 출력
		std::cout << "몬스터 추가: " << pToken << std::endl;

		// pToken이 nullptr을 맞이할 때까지 계속 가져오기
		pToken = strtok_s(nullptr, ",", &pContext);
	}

	std::cout << "찾는 몬스터를 입력해주세요. >> ";
	std::cin >> strSerach;

	for (int x = 0; x < MONSTER_COUNT; ++x)
	{
		if ((!strcmp(strSerach, arrMonster[x])) == true)
		{
			std::cout << "있다." << std::endl;
			break;
		}
		else if (x == (MONSTER_COUNT - 1))
		{
			std::cout << "없다." << std::endl;
		}
		else
		{
			continue;
		}
	}

	return 0;
}

