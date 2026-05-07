#pragma once

// ========================================
//     Windows 최소화 매크로
// ========================================
#ifndef NOMINMAX
#define NOMINMAX                    // std::min/max 충돌 방지
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN         // 불필요한 Windows 헤더 제외
#endif

// ========================================
//     기본 Windows 헤더
// ========================================
#include <windows.h>