#pragma once
#define SAFE_DELETE(p) if(p != nullptr) { delete p; p = nullptr; }
#define ROW_SIZE 40
#define COL_SIZE 20

#define BLOCK_WIDTH 4
#define BLOCK_HEIGHT 4