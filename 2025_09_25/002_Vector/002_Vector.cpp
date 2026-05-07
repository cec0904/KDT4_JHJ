#include "pch.h"
#include <iostream>
#include "CVector.h"

int main()
{
    CVector<int> mVec = { };

    mVec.Size();

    mVec.push_back(10);
    mVec.push_back(30);
    mVec.push_back(40);

    std::cout << mVec.Size() << std::endl;

    std::cout << mVec.back() << std::endl;

    std::cout << mVec.Front() << std::endl;

    mVec.Resize(50);

    std::cout << mVec.Size() << std::endl;

    return 0;
}
