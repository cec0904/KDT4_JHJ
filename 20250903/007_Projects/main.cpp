#include "pch.h"
#include <algorithm>
#include <random>

/// <summary>
/// 로또 Random_Suffle 버전
/// </summary>

std::vector<int> iLottoList = {};

int main()
{
    for (int x = 0; x < 45; ++x)
    {
        iLottoList.push_back(x + 1);
    }

    std::random_device rd;
    std::mt19937_64 RandomDevice(rd());

    std::shuffle(iLottoList.begin(), iLottoList.end(), RandomDevice);



    std::cout << "1등 당첨 번호 : ";

    for (int y = 0; y < 7; ++y)
    {
       if (y != 6)
       {
          
           std::cout << iLottoList[y] << " ";
       }
       else
       {
           std::cout << std::endl;

           std::cout << "보너스 번호 : ";

           std::cout << iLottoList[y] << " ";

           break;
       }
    }


    return 0;
}