#include <iostream>

#include <Windows.h>

int arrNumbers[20];
int arrLength = sizeof(arrNumbers) / sizeof(int);

bool bIsGameLoop = false;

int iInputValuePrev = 0;
int iInputValueNext = 0;

bool bPlayerBingo_Is_Open[20] = {false,};

int iWinCount = 0;


int main()
{
    srand((UINT)time(NULL));

    std::fill_n(arrNumbers, arrLength, 0);

    for (int x = 0; x < 10; ++x)
    {
        // 인덱스 0 ~9
        // 데이터 1 ~ 10;

        arrNumbers[x] = x + 1;

        //인덱스 10 ~ 19;
        //데이터 11 ~20;

        arrNumbers[x + 10] = x + 1;
    }

    {
        for (int x = 0; x < 100; ++x)
        {
            int iRandomIndex1 = rand() % 20;
            int iRandomIndex2 = rand() % 20;
            int iTempIndex = 0;

            arrNumbers[iTempIndex] = arrNumbers[iRandomIndex1];
            arrNumbers[iRandomIndex1] = arrNumbers[iRandomIndex2];
            arrNumbers[iRandomIndex2] = arrNumbers[iTempIndex];
        }
    }
    // init()
    {
        bIsGameLoop = true;
    }

    // GameLogic
    {
        while (bIsGameLoop == true)
        {
            system("cls");

            std::cout << "맞은 수 :" << iWinCount << std::endl;

            // Answer Board
            {
                for (int x = 0; x < 20; ++x)
                {
                    std::cout << arrNumbers[x] << "\t";

                    if (x == 9)
                    {
                        std::cout << std::endl;
                    }
                }
                std::cout << std::endl;
                std::cout << std::endl;
            }
            // IndexBoard
            {
                for (int y = 0; y < 2; ++y)
                {
                    for (int x = 0; x < 10; ++x)
                    {
                        if(y == 0)
                            std::cout << (x) << "\t";
                        else if(y == 1)
                            std::cout << ((y * 10) + x) << "\t";
                    }

                    std::cout << std::endl;

                    for (int x = 0; x < 10; ++x)
                    {

                        if (y == 0 && bPlayerBingo_Is_Open[x] == false)
                        {
                            std::cout << "*" << "\t";
                        }
                        else if (y == 1 && 
                            bPlayerBingo_Is_Open[(y * 10) + x] == false)
                        {
                            std::cout << "*" << "\t";
                        }

                        if (y == 0 && bPlayerBingo_Is_Open[x] == true)
                        {
                            std::cout << arrNumbers[x] << "\t";
                        }
                        else if (y == 1 &&
                            bPlayerBingo_Is_Open[(y * 10) + x] == true)
                        {
                            std::cout << arrNumbers[(y * 10) + x] << "\t";
                        }
                    }

                    std::cout << std::endl;
                }

                std::cout << std::endl;
            }

            // Input System
            {
                std::cout << "입력 값 : ";
                std::cout << ">> ";

                std::cin >> iInputValuePrev >> iInputValueNext;
                if (std::cin.fail() == true)
                {
                    std::cin.clear();
                    std::cin.ignore(INT_MAX, '\n');

                    continue;
                }
                else if ((iInputValuePrev < 0 && iInputValueNext > 20) || (iInputValueNext < 0 && iInputValueNext > 20))
                {
                    std::cout << "잘못된 인덱스를 골랐습니다."
                        << std::endl;
                    system("pause");

                    continue;
                }
                else if (iInputValuePrev == -1 
                    || iInputValueNext == -1)
                {
                    std::cout << "게임을 종료합니다." << std::endl;
                    system("pause");
                    bIsGameLoop = false;
                    break;
                }
            }

            // CheckSystem
            {
                if (arrNumbers[iInputValueNext] != arrNumbers[iInputValuePrev])
                {
                    bPlayerBingo_Is_Open[(char)iInputValueNext] = false;
                    bPlayerBingo_Is_Open[(char)iInputValuePrev] = false;
                    system("pause");
                    
                }
                else
                {
                    bPlayerBingo_Is_Open[(char)iInputValueNext] = true;
                    bPlayerBingo_Is_Open[(char)iInputValuePrev] = true;
                    ++iWinCount;
                    system("pause");
                }
            }

            {
                if (iWinCount >= 3)
                {
                    std::cout << "게임 종료" << std::endl;
                    system("pause");
                    exit(0);
                }
            }

        }
    }
}

