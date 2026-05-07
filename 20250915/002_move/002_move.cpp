#include "pch.h"
#include <Windows.h>
#include <cstring>
#include <iostream>
#include <utility>

class Info
{
public:
    char* m_strName = new char[64];

    Info()
    {
        strcpy_s(m_strName, sizeof(m_strName), "Hello");
    }

    Info(Info&& _Other) noexcept
    {
        m_strName = std::move(_Other.m_strName);
    }

    ~Info() = default;
public:

protected:

private:
};

class CStudent
{
public:
    // 행동
    void Ready_Study()
    {
        std::cout << "공부 하는 중..." << std::endl;
    }

    void Ready_Sleep()
    {
        std::cout << "숙면 중..." << std::endl;
    }

protected:
private:
    // 속성
    std::string m_Name = {};
    INT         m_iID = 0;
    INT         m_Age = 0;
};

int main()
{

    Info* pmB = new Info();

    Info mA = std::move(*pmB);

    delete pmB;
    pmB = nullptr;

    return 0;
}