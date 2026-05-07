#include "pch.h"

#define NAME_SIZE 256

int main()
{
#pragma region 이니셜 입력받기
    /*{
        char strName[NAME_SIZE];
        char strDest[NAME_SIZE];
        char strSrc[NAME_SIZE];

        ZeroMemory(strName, sizeof(strName));
        ZeroMemory(strDest, sizeof(strName));
        ZeroMemory(strSrc, sizeof(strName));
        int iArrayLength = (sizeof(strName) / sizeof(strName[0]));


        for (int x = 0; x < iArrayLength; ++x)
        {
            if (x == 0)
            {
                strName[x] = 'J';
            }
            else if (x == 1)
            {
                strName[x] = 'H';
            }
            else if (x == 2)
            {
                strName[x] = 'J';
            }
            else if (strName[x] == '\0')
            {
                break;
            }
        }

        cout << strName << endl;
    }*/
#pragma endregion

#pragma region 반복문을 이용한 입력 받기
    //////////////////////////////////////////////
    /// 반복문 통해서 입력 받기
    /////////////////////////////////////////////

    {
        char strSrcName[NAME_SIZE];
        char strDestName[NAME_SIZE];

        ZeroMemory(strSrcName, sizeof(strSrcName));
        ZeroMemory(strDestName, sizeof(strDestName));

        int iArrayLength = (sizeof(strSrcName) / sizeof(strSrcName[0]));

        cout << "이름을 입력해주세요. >>";

        cin >> strSrcName;

        int iArraySize = (sizeof(strSrcName) / sizeof(strSrcName[0]));

        for (int x = 0; x < iArrayLength; ++x)
        {
            strDestName[x] = strSrcName[x];

            if (strSrcName[x] == '\0')
            {
                break;
            }
        }

        cout << strDestName << endl;

        cin.clear();
        cin.ignore(INT_MAX, '\n');
        system("pause");
    }

    {
        char strSrcName[NAME_SIZE];
        char strDestName[NAME_SIZE];

        ZeroMemory(strSrcName, sizeof(strSrcName));
        ZeroMemory(strDestName, sizeof(strDestName));

        int iArrLength = (sizeof(strDestName) / sizeof(strDestName[0]));

       

        cout << "이름을 입력해주세요[공백 포함]. >>";
       
        cin.getline(strDestName, iArrLength);

        strcpy_s(strSrcName, sizeof(strDestName), strDestName);

        cout << strSrcName << endl;

        cin.clear();
        cin.ignore(INT_MAX, '\n');
        system("pause");
    }
#pragma endregion

#pragma region strcpy_s
    /*cout << strName << endl;


    cin >> strDest;

    strcpy_s(strSrc, sizeof(strSrc), strDest);

    cout << strSrc << endl;*/
#pragma endregion

    return 0;
}
