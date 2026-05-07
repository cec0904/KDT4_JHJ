#pragma once

// ========================================
//     Windows 최소화 매크로
// ========================================
#ifndef NOMINMAX
#define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

// ========================================
//     기본 Windows 헤더
// ========================================
#include <windows.h>

// ========================================
//     표준 라이브러리
// ========================================
#include <cstdlib>
#include <cstdio>
#include <cassert>