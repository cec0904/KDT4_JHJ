#include "pch.h"

bool bIsSame = false;

int arrRandomNumbers[3] = {};
int arrPlayerRandomNumbers[3] = {};

bool bIsCheck = false;

int iBallCount = 0;
int iStrikeCount = 0;
int iOutCount = 0;

int main(void)
{
	srand((UINT)time(NULL));

	/*{
		std::vector<int> vec1 = { 1,2,3,4,5,6,7,8,9 };
		std::vector<int> vec2 = {};

		std::random_device rd;
		std::mt19937_64 RandomDevice(rd());

		std::shuffle(vec1.begin(), vec1.end(), RandomDevice);

		for (int y = 0; y < 3; ++y)
		{
			vec2.push_back(vec1[y]);

			cout << vec2[y] << " ";
		}
	}*/

    for (int x = 0; x < 3; )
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

    {
        while (true)
        {

            iStrikeCount = 0;
            iBallCount = 0;

            for (int y = 0; y < 3; ++y)
            {
                cin >> arrPlayerRandomNumbers[y];
            }


            // 플레이어
            for (int y = 0; y < 3; ++y)
            {
                // 컴퓨터
                for (int x = 0; x < 3; ++x)
                {
                    // 값 같아?
                    if (arrPlayerRandomNumbers[y] == arrRandomNumbers[x])
                    {
                        // 배열의 인덱스 같아?
                        if (x == y)
                        {
                            ++iStrikeCount;
                        }
                        // 아니면, 볼이야
                        else
                        {
                            ++iBallCount;
                        }
                    }
                    
                }
            }
            // OUT 누적()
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
                cout << iStrikeCount << " 스트라이크," << " " << iBallCount << " 볼\n";
            }

            if (iStrikeCount >= 3)
            {
                break;
            }
        }
    }
	return 0;
}
