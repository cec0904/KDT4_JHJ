#include "pch.h"
#include <vector>

int main()
{
    int iNumber = 100;
    int* iPtr = nullptr;
    iPtr = &iNumber;

    void* pVoid = reinterpret_cast<void*>(iPtr);

    std::cout << typeid(pVoid).name() << std::endl;

    std::vector<void*> adressArr;
    adressArr.push_back(iPtr);

    float* pPi = new float(3.14f);
    adressArr.push_back(reinterpret_cast<void*>(pPi));

    // 원시 포인터 방식
    void* pPast = (void*)pPi;
    
    std::cout << iNumber << std::endl;
    std::cout << pVoid << std::endl;

    return 0;
}
