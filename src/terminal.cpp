#include "terminal.hpp"

#include <windows.h>

#include <cstdio>

Terminal::Terminal() : width(80), height(24) {
    update_size();
}

void Terminal::update_size() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(h, &csbi)) {
        width = csbi.srWindow.Right - csbi.srWindow.Left;
        height = csbi.srWindow.Bottom - csbi.srWindow.Top;
    }
}

void Terminal::clear() {
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD count;
    COORD home = {0, 0};
    GetConsoleScreenBufferInfo(h, &csbi);
    DWORD size = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(h, ' ', size, home, &count);
    FillConsoleOutputAttribute(h, csbi.wAttributes, size, home, &count);
    SetConsoleCursorPosition(h, home);
}

void Terminal::move_cursor_home() {
    COORD home = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), home);
}

void Terminal::print(const char *str) {
    std::fputs(str, stdout);
}