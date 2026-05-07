#include "pch.h"
#include <iostream>

/*오버로딩 (OverLoading)*/

void AddFunc(int _Num01, int _Num02, INT* const Result);
void AddFunc(float _Num01, float _Num02, FLOAT* const Result);
void AddFunc(double _Num01, double _Num02, DOUBLE* const Result);
void AddFunc(char _Num01, char _Num02, CHAR* const Result);

void DivFunc(int _Num01, int _Num02, INT* const Result);
void DivFunc(float _Num01, float _Num02, FLOAT* const Result);
void DivFunc(double _Num01, double _Num02, DOUBLE* const Result);
void DivFunc(char _Num01, char _Num02, CHAR* const Result);

void MulFunc(int _Num01, int _Num02, INT* const Result);
void MulFunc(float _Num01, float _Num02, FLOAT* const Result);
void MulFunc(double _Num01, double _Num02, DOUBLE* const Result);
void MulFunc(char _Num01, char _Num02, CHAR* const Result);

int main()
{

    INT     iResult = 0;
    FLOAT   fResult = 0.0f;
    DOUBLE  dReuslt = 0.0;
    CHAR    cRESULT = '\0';

    AddFunc(10, 20, &iResult);
    AddFunc(10.5f, 21.2f, &fResult);
    AddFunc(10.5, 21.2, &dReuslt);
    AddFunc('A', 'C', &cRESULT);

    std::cout << iResult << std::endl;
    std::cout << fResult << std::endl;
    std::cout << dReuslt << std::endl;
    std::cout << cRESULT << std::endl;

    DivFunc(10, 20, &iResult);
    DivFunc(10.5f, 21.2f, &fResult);
    DivFunc(10.5, 21.2, &dReuslt);
    DivFunc('A', 'C', &cRESULT);

    std::cout << iResult << std::endl;
    std::cout << fResult << std::endl;
    std::cout << dReuslt << std::endl;
    std::cout << cRESULT << std::endl;

    MulFunc(10, 20, &iResult);
    MulFunc(10.5f, 21.2f, &fResult);
    MulFunc(10.5, 21.2, &dReuslt);
    MulFunc('A', 'C', &cRESULT);

    std::cout << iResult << std::endl;
    std::cout << fResult << std::endl;
    std::cout << dReuslt << std::endl;
    std::cout << cRESULT << std::endl;
}



void AddFunc(int _Num01, int _Num02, INT* const Result)
{
    (*Result) = (_Num01 + _Num02);
}

void AddFunc(float _Num01, float _Num02, FLOAT* const Result)
{
    (*Result) = (_Num01 + _Num02);
}

void AddFunc(double _Num01, double _Num02, DOUBLE* const Result)
{
    (*Result) = (_Num01 + _Num02);
}

void AddFunc(char _Num01, char _Num02, CHAR* const Result)
{
    (*Result) = (_Num01 + _Num02);
}



void DivFunc(int _Num01, int _Num02, INT* const Result)
{
    (*Result) = (_Num01 / _Num02);
}

void DivFunc(float _Num01, float _Num02, FLOAT* const Result)
{
    (*Result) = (_Num01 / _Num02);
}

void DivFunc(double _Num01, double _Num02, DOUBLE* const Result)
{
    (*Result) = (_Num01 / _Num02);
}

void DivFunc(char _Num01, char _Num02, CHAR* const Result)
{
    (*Result) = (_Num01 / _Num02);
}



void MulFunc(int _Num01, int _Num02, INT* const Result)
{
    (*Result) = (_Num01 * _Num02);
}

void MulFunc(float _Num01, float _Num02, FLOAT* const Result)
{
    (*Result) = (_Num01 * _Num02);
}

void MulFunc(double _Num01, double _Num02, DOUBLE* const Result)
{
    (*Result) = (_Num01 * _Num02);
}

void MulFunc(char _Num01, char _Num02, CHAR* const Result)
{
    (*Result) = (_Num01 * _Num02);
}

