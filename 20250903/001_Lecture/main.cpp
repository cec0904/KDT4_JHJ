#include "pch.h"

using namespace std;

#pragma region 자료형의 형변환
// 1. Byte 단위로 작은 단위에서 -> 큰 단위 (데이터 손실 없음)
// 2, Byte 단위로 큰 단위에서 -> 작은 단위로 가면 (데이터 손실 있음)

// 따라서, 묵시적 형 변환 보다는, 명시적으로 형 변환 하는 것이 좋다.
#pragma endregion

// 학점 출력하기

// while문 원할 떄 까지 반복하기

// 점수를 입력하면 학점을 출력해주는 프로그램

// 90 ~ 100이하 A
// 80 ~89 B
// 70 ~ 79 C
// 60 ~ 69 D
// 0 ~ 59 F
// (숫자만 입력 받을 수 있도록 하기)
// 그 외는 잘못된 입력입니다.


int iScore = 0;
bool bIsLoop = true;

int main(void)
{
#pragma region 학점 출력하기
	/*{
		while (bIsLoop == true)
		{
			// System을 정리한다.
			system("cls");

			cout << "========= 학점 등급 계산기 =========" << endl;
			cout << "점수를 입력하세요. >>";

			cin >> iScore;

			// cin.fail로 잘못된 입력을 받았는지, 확인
			if (cin.fail() == true)
			{
				// 버퍼 클리어
				cin.clear();
				// '\n'즉 엔터 입력 전까지 입력 값 무시
				cin.ignore(INT_MAX, '\n');
				continue;
			}

			// 1. 90 이상 이고, 100 이하라면,
			if (iScore >= 90 && iScore <= 100)
			{
				cout << "A" << endl;
				system("pause");
			}
			// 2. 80 이상 이고, 89 이하라면,
			else if (iScore >= 80 && iScore <= 89)
			{
				cout << "B" << endl;
				system("pause");
			}
			// 3. 70 이상이고, 79 이하라면,
			else if (iScore >= 70 && iScore <= 79)
			{
				cout << "C" << endl;
				system("pause");
			}
			// 4. 60 이상이고, 69 이하라면
			else if (iScore >= 60 && iScore <= 69)
			{
				cout << "D" << endl;
				system("pause");
			}
			// 5. 0 이상이고, 59 이하라면
			else if (iScore >= 0 && iScore <= 59)
			{
				cout << "F" << endl;
				system("pause");
			}
			// 6. -99 라면,
			else if (iScore == -99)
			{
				// 6-1. Loop 종료
				bIsLoop = false;
				cout << "프로그램을 종료합니다." << endl;
				system("pause");
			}
			// 7. 그 외 나머지
			else
			{
				// Console Output 출력
				cout << "잘못 된 입력" << endl;
				// System Pause
				system("pause");
			}
		}

	}*/
#pragma endregion

#pragma region Switch문
	/*{
		while (bIsLoop == true)
		{
			system("cls");

			cout << "점수를 입력해주세요. >>" << endl;

			cin >> iScore;

			if (cin.fail() == true)
			{
				cin.clear();
				cin.ignore(INT_MAX, '\n');
				continue;
			}

			switch (iScore)
			{
			case 100:
			case 99:
			case 98:
			case 97:
			case 96:
			case 95:
			case 94:
			case 93:
			case 92:
			case 91:
			case 90:
			{
				cout << "A 입니다." << endl;
				system("pause");

				break;
			}
			case 89:
			case 88:
			case 87:
			case 86:
			case 85:
			case 84:
			case 83:
			case 82:
			case 81:
			case 80:
			{
				cout << "B 입니다." << endl;
				system("pause");

				break;
			}
			case 79:
			case 78:
			case 77:
			case 76:
			case 75:
			case 74:
			case 73:
			case 72:
			case 71:
			case 70:
			{
				cout << "C 입니다." << endl;
				system("pause");

				break;
			}
			case 69:
			case 68:
			case 67:
			case 66:
			case 65:
			case 64:
			case 63:
			case 62:
			case 61:
			case 60:
			{
				cout << "D 입니다." << endl;
				system("pause");

				break;
			}
			case 59:
			case 58:
			case 57:
			case 56:
			case 55:
			case 54:
			case 53:
			case 52:
			case 51:
			case 50:
			case 49:
			case 48:
			case 47:
			case 46:
			case 45:
			case 44:
			case 43:
			case 42:
			case 41:
			case 40:
			case 39:
			case 38:
			case 37:
			case 36:
			case 35:
			case 34:
			case 33:
			case 32:
			case 31:
			case 30:
			case 29:
			case 28:
			case 27:
			case 26:
			case 25:
			case 24:
			case 23:
			case 22:
			case 21:
			case 20:
			case 19:
			case 18:
			case 17:
			case 16:
			case 15:
			case 14:
			case 13:
			case 12:
			case 11:
			case 10:
			case 9:
			case 8:
			case 7:
			case 6:
			case 5:
			case 4:
			case 3:
			case 2:
			case 1:
			case 0:
			{
				cout << "F 입니다." << endl;
				system("pause");

				break;
			}
			case -99:
			{
				cout << "종료합니다." << endl;
				system("pause");
				// bIsLoop = false;
				// return 0;
				::exit(0);
				break;
			}
			default:
			{
				cout << "잘못된 입력입니다." << endl;
				system("pause");

				break;
			}
			}
		}
	}*/
#pragma endregion

	return 0;
}
