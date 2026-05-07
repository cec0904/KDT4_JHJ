#pragma once

#define ERR_BOX(MESSAGE) MessageBox(nullptr, TEXT(MESSAGE), TEXT(MESSAGE), MB_OK | MB_ICONERROR); assert(0);

const size_t	ROW_SIZE(20);
const size_t	COL_SIZE(20);

#include <SnakeGame/Snake_Function.h>
#include <SnakeGame/Snake_Struct.h>

