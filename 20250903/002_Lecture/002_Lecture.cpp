#include "pch.h"


bool    bIsLoop = true;
int     iInput = 0;
char    chRank = '\0';

int main()
{
#pragma region Switch문 팁
	/*{
	   int n = 0;

	   cout << "입력 : ";
	   cin >> n;

	   switch (n)
	   {
	   case 1:
	   {
		   cout << "1 입니다." << endl;
		   break;
	   }
	   case 2:
	   {
		   cout << "2 입니다." << endl;
		   break;
	   }
	   case 3:
	   {
		   cout << "3 입니다." << endl;
		   break;
	   }
	   case 4:
	   {
		   cout << "4 입니다." << endl;
		   break;
	   }
	   default:
	   {
		   cout << "그 외의 값들을 받을 수 있습니다." << endl;
		   break;
	   }
	   }
   }*/
#pragma endregion
	cout << endl;

#pragma region if문과 switch문의 조합

	while (bIsLoop == true)
	{
		//화면을 클리어한다.
		system("cls");

		// Console OutPut을 통하여, 텍스트를 출력한다.
		cout << "입력을 받아보세요. >> ";

		//입력을 받는다.
		cin >> iInput;

		// 1. 숫자만 받도록 한다.
		if (cin.fail() == true)
		{
			// 버퍼를 클리어 해준다.
			cin.clear();
			// '\n'까지의 입력받은 문자들을 무시한다.(제외)
			cin.ignore(INT_MAX, '\n');

			system("pause");
			continue;
		}
		// 90 이상 그리고, 100이하
		if (iInput >= 90 && iInput <= 100)
		{
			// chRank에 'A'문자열을 집어넣는다.
			chRank = 'A';
		}
		// 80 이상 그리고 89이하
		else if (iInput >= 80 && iInput <= 89)
		{
			chRank = 'B';
		}

		// 70 이상 그리고 79이하
		else if (iInput >= 70 && iInput <= 79)
		{
			chRank = 'C';
		}
		// 60 이상 그리고 69이하
		else if (iInput >= 60 && iInput <= 69)
		{
			chRank = 'D';
		}
		// 0 이상 그리고 59이하
		else if (iInput >= 0 && iInput <= 59)
		{
			chRank = 'F';
		}
		// -99라면, 종료
		else if (iInput == -99)
		{
			bIsLoop = false;
			//return 0;
			//break;
			continue;
		}
		else
		{
			cout << "잘못된 입력 값 입니다." << endl;
			system("pause");
		}

		switch (chRank)
		{
		case 'a':
		case 'A':
		{
			cout << "A 입니다." << endl;
			system("pause");
			break;
		}
		case 'b':
		case 'B':
		{
			cout << "B 입니다." << endl;
			system("pause");
			break;
		}
		case 'c':
		case 'C':
		{
			cout << "C 입니다." << endl;
			system("pause");
			break;
		}
		case 'd':
		case 'D':
		{
			cout << "D 입니다." << endl;
			system("pause");
			break;
		}
		case 'f':
		case 'F':
		{
			cout << "F 입니다." << endl;
			system("pause");
			break;
		}
		default:
		{
			// 항상 Default 넣는 습관을 가지는 것이 좋다.
			break;
		}
		}
	}
#pragma endregion


}
