#include "pch.h"

const int MONSTER_SIZE = 10;
const int MONSTER_STRING_LENGTH = 1024;

int iIndexCount = 0;

char MonsterList[] = "Goblin,Orc,Dragon,Skeleton,Zombie,Troll,Vampire,Ghost,Hydra,Slime";

char arrSplitMonsterList[MONSTER_SIZE][MONSTER_STRING_LENGTH] = {};

char strSerch[MONSTER_STRING_LENGTH] = {};

int main()
{
    char*   pToken = nullptr;
    char*   pContext = nullptr;


    pToken  =   strtok_s(MonsterList, ",", &pContext);

    while (pToken != nullptr && iIndexCount < MONSTER_SIZE)
    {
        strcpy_s(arrSplitMonsterList[iIndexCount], pToken);
        iIndexCount++;


        pToken = strtok_s(NULL, ",", &pContext);
    }


	std::cout << "찾는 몬스터를 입력해주세요. >> ";
	std::cin >> strSerch;

	for (int x = 0; x < MONSTER_SIZE; ++x)
	{
		if ((!strcmp(strSerch, arrSplitMonsterList[x])) == true)
		{
			std::cout << "있다." << std::endl;
			break;
		}
		else if (x == (MONSTER_SIZE - 1))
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