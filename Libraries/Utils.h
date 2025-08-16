#pragma once

#include <iostream>
#include <windows.h>
using namespace std;

namespace Utils
{
    enum enColor
    {
        Black  = 0, Gray        = 8,
        Blue   = 1, LightBlue   = 9,
        Green  = 2, LightGreen  = 10,
        Aqua   = 3, LightAqua   = 11,
        Red    = 4, LightRed    = 12,
        Purple = 5, LightPurple = 13,
        Yellow = 6, LightYellow = 14,
        White  = 7, BrightWhite = 15
    };


    void Swap(int& A, int& B)
    {
        int Temp;

        Temp = A;
        A = B;
        B = Temp;
    }

    string Tabs(short NumberOfTabs)
    {
        string t = "";

        for (short i = 0; i < NumberOfTabs; i++)
            t += "\t";

        return t;
    }

    void ResetScreen()
    {
        system("color 0F");
        system("cls");
    }

    void ColorScreen(enColor Text = BrightWhite, enColor Background = Black)
    {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        WORD color = (Background << 4) | Text;
        SetConsoleTextAttribute(hConsole, color);
    }
}