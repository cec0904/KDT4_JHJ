#include "pch.h"
#include "CMainConsoleWindow.h"

int main()
{
    CMainConsoleWindow::Create();

    CMainConsoleWindow::Get()->Run();

    CMainConsoleWindow::Delete();

    return 0;
}