#include "Profiler_windows.hpp"
#include "../engine/TypesAndConsts.hpp"
#include "../bot/InvalidBot.hpp"
#include "../bot/MyBot.hpp"
#include "../engine/Engine.hpp"
#include <iostream>
#include <fstream>
#include <windows.h>
#include <conio.h>
#include <array>
#include <ctime>

#define DEBUG TRUE

using std::array;
using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::fstream;

void Profiler_windows::Log(Field& field)
{
    fstream file;
    file.open("Log.txt", std::ios::out | std::ios::app);
    for (int i = 0; i < FIELD_SIZE; i++)
    {
        for (int j = 0; j < FIELD_SIZE; j++)
        {
            file << field[i][j];
        }
        file << endl;
    }
    file << "\n\n";
    file.close();
}

enum Cell {
    ALIVE,
    HITTEN,
    MISSED,
    KILLED
};
HANDLE hout;

void print(char c, bool newc)
{
    CONSOLE_SCREEN_BUFFER_INFO csbiInfo;
    GetConsoleScreenBufferInfo(hout, &csbiInfo);
    WORD wOldColorAttrs = csbiInfo.wAttributes;
    switch (c)
    {
        case 's':
            SetConsoleTextAttribute(hout, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
            cout << 'o'; break;
        case 'h':
            SetConsoleTextAttribute(hout, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);
            cout << 'h'; break;
        case 'x':
            SetConsoleTextAttribute(hout, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED );
            cout << 'x'; break;
        case 'o':
            SetConsoleTextAttribute(hout, FOREGROUND_INTENSITY);
            cout << '.'; break;
        case 'k':
            SetConsoleTextAttribute(hout, FOREGROUND_BLUE | FOREGROUND_RED | FOREGROUND_INTENSITY );
            cout << 'k'; break;
        default:
            cout << ' '; break;
    }
    SetConsoleTextAttribute(hout, wOldColorAttrs);
}

void Profiler_windows::PrintField(const Field& field)
{
    DWORD l;
    COORD point = {0, 0};
    hout = GetStdHandle(STD_OUTPUT_HANDLE);
    FillConsoleOutputAttribute(hout, 0, 2000, point, &l);

    for (int i = 0; i < FIELD_SIZE; i++)
    {
        for (int j = 0; j < FIELD_SIZE; j++)
        {
            //point.X = i * 2;
            //point.Y = j;
            //SetConsoleCursorPosition(hout, point);
            print(field[i][j], false);
            cout << " ";
        }
        cout << endl;
    }

    //point.X = 0;
    //point.Y = FIELD_SIZE + 3;

    CONSOLE_SCREEN_BUFFER_INFO csbiInfo;
    GetConsoleScreenBufferInfo(hout, &csbiInfo);
    WORD wOldColorAttrs = csbiInfo.wAttributes;
    WORD light = ( BACKGROUND_BLUE | BACKGROUND_GREEN | BACKGROUND_RED | BACKGROUND_INTENSITY | FOREGROUND_INTENSITY );

    SetConsoleTextAttribute(hout, light);
    //SetConsoleCursorPosition(hout, point);
    cout << endl << endl << "Press 'Power' to continue" << endl << endl;

    SetConsoleTextAttribute(hout, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    cout << "    o - alive ship\n";
    SetConsoleTextAttribute(hout, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_INTENSITY);
    cout << "    h - hitten ship\n";
    SetConsoleTextAttribute(hout, FOREGROUND_BLUE | FOREGROUND_RED | FOREGROUND_INTENSITY);
    cout << "    k - killed ship\n";
    SetConsoleTextAttribute(hout, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_RED);
    cout << "    x - missed shoot\n";
    SetConsoleTextAttribute(hout, FOREGROUND_INTENSITY);
    cout << "    . - field\n\n";

    getch();
}