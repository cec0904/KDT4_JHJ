#include "pch.h"
#include "CInfo.h"

int main()
{
    CInfo Info = CInfo("정형준", 1002, 65, 70, 55);

    Info.Print_StudentInfo();

    Info.Set_Name("윤영호");
    Info.Set_ID(1004);
    Info.Set_Kor(55);
    Info.Set_Eng(65);
    Info.Set_Math(70);

    Info.Reset();

    Info.Print_StudentInfo();

    return 0;
}
