#include "pch.h"

int arrRandomNumbers[3] = {};
int iPlayerNumber[3] = {};

int iIndexCount = (sizeof(arrRandomNumbers) / sizeof(arrRandomNumbers[0]));

bool bIsGameLoop = true;

UINT iBallCount = 0;
UINT iStrikeCount = 0;
UINT iOutCount = 0;

void Ready_RandomSystem();
void Ready_InputSystem();
void MainGameApp();

int main()
{
#pragma message("BaseBall")
    srand(static_cast<unsigned int>(time(NULL)));

    Ready_RandomSystem();

    cout << std::endl;

    while (bIsGameLoop == true)
    {
        Ready_InputSystem();
        MainGameApp();
    }

    return 0;

#pragma message("BaseBall")
}

void Ready_RandomSystem()
{
    // 1. 랜덤한 숫자 3개 받기 (1~9, 중복 X)

    // 증가식은 (옵션)
    for (int x = 0; x < iIndexCount; )
    {
        int RandomNumber = (rand() % 9) + 1; // 1 ~ 9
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
            cout << arrRandomNumbers[x] << " ";
            // x를 증가
            ++x;
        }
    }
    std::cout << std::endl;
}

/// <summary>
/// 숫자를 3번 입력
/// </summary>
void Ready_InputSystem()
{
    cout << "숫자 3개를 입력하세요(1 ~ 9 중복없음): ";
    cin >> iPlayerNumber[0] >> iPlayerNumber[1] >> iPlayerNumber[2];
}

void MainGameApp()
{
    // 시도마다 초기화
    iBallCount = 0;
    iStrikeCount = 0;

    // 판정
    // 바깥쪽 for문은 플레이어의 Index
    for (int iIndexPos = 0; iIndexPos < iIndexCount; ++iIndexPos)
    {
        // 안쪽 for문은 컴퓨터의 Index
        for (int iComIndexPos = 0; iComIndexPos < iIndexCount; ++iComIndexPos)
        {
            // 만약에 인덱스에 있는 값이 똑같아?
            if (iPlayerNumber[iIndexPos] == arrRandomNumbers[iComIndexPos])
            {
                // 인덱스가 같아?
                if (iIndexPos == iComIndexPos)
                {
                    // 그렇다면 플레이어의 인덱스, 컴퓨터의 인덱스도 같으니까
                    // 스트라이크
                    ++iStrikeCount;
                }
                else
                {
                    // 값은 똑같지만, 위치가 다르니까
                    // 볼
                    ++iBallCount;
                }
            }
        }
    }

    // 결국에 볼도 없고, 스트라이크도 없어?
    if (iStrikeCount == 0 && iBallCount == 0)
    {
        // 그럼 아웃이네
        ++iOutCount;
        cout << "아웃! (누적 아웃: " << iOutCount << ")\n";
    }
    // 근데 스트라이크 또는 볼이 카운트가 있어?
    else
    {
        // 그러면 스트라이크, 볼이 몇개인지 출력
        cout << iStrikeCount << " 스트라이크," << " == " << iBallCount << " 볼\n";
    }

    // 스트라이크가 3개야?
    if (iStrikeCount >= 3)
    {
        // 정답 (게임 끝)
        cout << "정답! 게임 종료\n";
        // 루프 종료
        bIsGameLoop = false; // 대입으로 종료
    }
}
