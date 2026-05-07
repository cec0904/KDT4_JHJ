#include "pch.h"
#include "CGameEngineStringConvert.h"

#include <sstream>
#include <string>
#include <Windows.h> // MultiByteToWideChar를 위해 필요

CGameEngineStringConvert::CGameEngineStringConvert()
{

}

CGameEngineStringConvert::~CGameEngineStringConvert()
{

}

std::string CGameEngineStringConvert::ConsoleWStringToString(const std::wstring& _wstr)
{
    if (_wstr.empty())
    {
        return "";
    }

    // 1. 필요한 버퍼 크기 계산 (UTF-8로 변환 가정)
    INT Size_needed = WideCharToMultiByte(
        CP_UTF8,            // 대상 코드 페이지 (UTF-8)
        0,                  // 플래그 (0 = 기본 동작)
        _wstr.c_str(),       // 원본 와이드 문자열
        (INT)_wstr.length(), // 원본 문자열 길이
        NULL,               // 출력 버퍼 (크기 계산용)
        0,                  // 출력 버퍼 크기 (0)
        NULL,               // 기본 문자
        NULL                // 기본 문자 사용 여부
    );

    // 2. 변환 결과를 저장할 std::string을 필요한 크기로 조정
    std::string StrTo(Size_needed, '\0');

    // 3. 실제 변환 수행
    WideCharToMultiByte(
        CP_UTF8,
        0,
        _wstr.c_str(),
        (int)_wstr.length(),
        StrTo.data(),          // 출력 버퍼 시작 주소
        Size_needed,        // 출력 버퍼 크기
        NULL,
        NULL
    );

    return StrTo;
}



// 반환 타입을 std::wstring으로 수정했습니다.
std::wstring CGameEngineStringConvert::ConsoleStringToWString(const std::string& _str)
{
    // 널 문자열 처리
    if (_str.empty())
    {
        return L""; // L"" 또는 std::wstring{}과 동일
    }

    // 1. 필요한 와이드 문자(wchar_t) 개수 계산
    // str.length()를 사용하면 널 문자는 포함하지 않은 문자열 길이만 변환합니다.
    INT Size_needed = MultiByteToWideChar(
        CP_UTF8,                // 원본 코드 페이지: UTF-8
        0,                      // 플래그: 기본 동작
        _str.c_str(),            // 원본 바이트 문자열 포인터
        (INT)_str.length(),      // 원본 문자열의 길이 (널 문자 제외)
        NULL,                   // 출력 버퍼: 크기 계산용이므로 NULL
        0                       // 출력 버퍼 크기: 크기 계산용이므로 0
    );

    // 에러 체크: 변환이 실패하면 0을 반환합니다.
    if (Size_needed == 0)
    {
        // 변환 실패 시 비어있는 wstring 반환
        return std::wstring();
    }

    // 2. 변환 결과를 저장할 std::wstring을 필요한 크기로 준비
    // Size_needed 크기로 조정하며, 내부적으로 널 문자를 추가할 공간은 std::wstring이 관리합니다.
    std::wstring WStrTo(Size_needed, L'\0');

    // 3. 실제 변환 수행
    MultiByteToWideChar(
        CP_UTF8,
        0,
        _str.c_str(),
        (INT)_str.length(),
        // WStrTo.data()는 C++17부터 유효한 비const 포인터를 반환합니다. 
        // 이전 버전에서는 &WStrTo[0]을 사용해야 할 수도 있습니다.
        WStrTo.data(),
        Size_needed             // 출력 버퍼 크기 (wchar_t 개수)
    );

    // 변환된 와이드 문자열 반환
    return WStrTo;
}


