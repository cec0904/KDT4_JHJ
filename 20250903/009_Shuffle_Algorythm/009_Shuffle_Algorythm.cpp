#include "pch.h"

int arrLottoList[45] = {};

int iTemp = 0;

int iValue1 = 0;
int iValue2 = 0;

int main()
{
    srand((UINT)time(NULL));

    for (int i = 0; i < 45; ++i)
    {
        arrLottoList[i] = (i + 1);
    }


    for (int y = 0; y < 100; ++y)
    {
        iValue1 = rand() % 45;
        iValue2 = rand() % 45;

        iTemp = iValue1;
        iValue1 = iValue2;
        iValue2 = iTemp;

        arrLottoList[iValue1] = arrLottoList[iValue2];
    }

    std::cout << "로또 번호 : ";
    for (int x = 0; x < 7; ++x)
    {
        if (x == 6)
        {
            std::cout << std::endl;
            std::cout << "보너스 번호 : ";
            cout << arrLottoList[x] << " ";
        }
        else
        {
            cout << arrLottoList[x] << " ";
        }
    }

    return 0;
}