// 008_iLottoBasic.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include "pch.h"
#include <iostream>

int arrRandomNumbers[7] = {};

int main()
{
    srand((unsigned int)time(NULL));

    for (int x = 0; x < 7; )
    {
        int RandomNumber = (rand() % 45) + 1; // 1 ~ 45
        bool bIsSame = false;

        for (int k = 0; k < x; ++k)
        {
            // 똑같아?
            if (arrRandomNumbers[k] == RandomNumber)
            {
                // 그러면 bIsSame을 true;
                bIsSame = true;
                break;
            }
        }
        // bISame이 false라면 
        if (bIsSame == false)
        {
            // 배열에 집어넣고,
            // Array에 집어넣고,
            arrRandomNumbers[x] = RandomNumber;

            // 숫자를 출력한다.
            //std::cout << arrRandomNumbers[x] << " ";
            // x를 증가
            ++x;
        }
    }

    std::cout << "1등 당첨 번호 : ";

    for (int y = 0; y < 6; ++y)
    {
        std::cout << arrRandomNumbers[y] << " ";
    }

    std::cout << std::endl;

    std::cout << "보너스 번호 : ";
    std::cout << arrRandomNumbers[6] << " ";
}

