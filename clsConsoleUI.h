
// Some helpers in this file were drafted with an AI assistant.
// I reviewed, adjusted, and tested every line before keeping it.

#pragma once
#include <iostream>
#include <string>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

class clsConsoleUI
{
public:
    static void Init()
    {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);

        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut == INVALID_HANDLE_VALUE || hOut == nullptr)
            return;

        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode))
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
    }

    static std::string Reset() { return "\033[0m"; }
    static std::string Bold() { return "\033[1m"; }
    static std::string Red() { return "\033[31m"; }
    static std::string Green() { return "\033[32m"; }
    static std::string Yellow() { return "\033[33m"; }
    static std::string Blue() { return "\033[34m"; }
    static std::string Magenta() { return "\033[35m"; }
    static std::string Cyan() { return "\033[36m"; }
    static std::string White() { return "\033[37m"; }
    static std::string Gray() { return "\033[90m"; }

    static std::string Paint(const std::string& Text, std::string Color)
    {
        return Color + Text + Reset();
    }

    static void ClearScreen()
    {
#ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut == INVALID_HANDLE_VALUE) return;

        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode) &&
            (mode & ENABLE_VIRTUAL_TERMINAL_PROCESSING))
        {
            std::cout << "\033[2J\033[3J\033[H" << std::flush;
            return;
        }

        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (!GetConsoleScreenBufferInfo(hOut, &csbi)) return;

        DWORD cellCount = csbi.dwSize.X * csbi.dwSize.Y;
        DWORD written;
        COORD home = { 0, 0 };
        FillConsoleOutputCharacterA(hOut, ' ', cellCount, home, &written);
        FillConsoleOutputAttribute(hOut, csbi.wAttributes, cellCount, home, &written);
        SetConsoleCursorPosition(hOut, home);
#else
        std::cout << "\033[2J\033[3J\033[H" << std::flush;
#endif
    }

    inline static const std::string Margin = "\t\t\t\t";

    static std::string Tabs(int Num)
    {
        std::string Tabs = "";
        for (int i = 0; i < Num; i++)
            Tabs += "\t";
        return Tabs;
    }

    static void Pause() {
        std::string Dummy;
        std::getline(std::cin, Dummy);
    }
};
