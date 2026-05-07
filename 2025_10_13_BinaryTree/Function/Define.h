#pragma once
#include <cassert>

#define BEGIN(NAME_SPACE) namespace NAME_SPACE {

#define END }

#define ERR_MSG_BOX(__TEXT__) MessageBoxA(nullptr, __TEXT__, __TEXT__, MB_OK | MB_ICONERROR); assert(0)

#define SAFE_NULL(__PTR__) if (__PTR__ != nullptr) {__PTR__ = nullptr;}