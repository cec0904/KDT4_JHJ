#include "pch.h"

const int ROW = 5;
const int COL = 5;

int Bingo[5][5] = {};

void BingoValueSetting(int _arr[][5])
{
    for (int y = 0; y < ROW; ++y)
    {
        for (int x = 0; x < COL; ++x)
        {
            _arr[y][x] = (y * COL) + x + 1;
        }
    }
}

void Print_Array(int _arr[][5])
{
    for (int y = 0; y < ROW; ++y)
    {
        for (int x = 0; x < COL; ++x)
        {
            std::cout << _arr[y][x] << "\t";
        }
        std::cout << std::endl;
        std::cout << std::endl;
    }
}

int main()
{
    BingoValueSetting(Bingo);
    Print_Array(Bingo);
    

    return 0;
}
