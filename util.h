#pragma once
#include <windows.h>
#include <conio.h>
#include <vector>
#include <string>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cerrno>
#include <cstdlib>
#include <ctime>
#include <cstring>

#pragma comment(lib,"user32.lib")
#pragma comment(lib,"kernel32.lib")

using namespace std;

const int LLAVES_NIVEL1 = 3;
const int LLAVES_NIVEL2 = 6;
const int LLAVES_NIVEL3 = 10;

const int ENEMIGOS_N1 = 1;
const int ENEMIGOS_N2 = 2;
const int ENEMIGOS_N3 = 3;

const int ALIADOS_N1 = 1;
const int ALIADOS_N2 = 1;
const int ALIADOS_N3 = 2;

HANDLE SALIDA = GetStdHandle(STD_OUTPUT_HANDLE);

void configurar_codigo_pagina() { SetConsoleOutputCP(437); SetConsoleCP(437); }
void cambiar_color(int c) { SetConsoleTextAttribute(SALIDA, (unsigned short)c); }
void ocultar_cursor() { CONSOLE_CURSOR_INFO ci; ci.dwSize = 1; ci.bVisible = FALSE; SetConsoleCursorInfo(SALIDA, &ci); }
void ir_a(int x, int y) { COORD c; c.X = (SHORT)x; c.Y = (SHORT)y; SetConsoleCursorPosition(SALIDA, c); }
bool tecla(int vk) { return (GetAsyncKeyState(vk) & 0x8000) != 0; }

void iniciar_consola(int columnas, int filas, SHORT alto_fuente = 24, const wchar_t* fuente = L"Lucida Console") {
    if (!GetConsoleWindow()) AllocConsole();

    HANDLE hsal = GetStdHandle(STD_OUTPUT_HANDLE);
    HANDLE hent = GetStdHandle(STD_INPUT_HANDLE);
    SALIDA = hsal;

    SetConsoleTitleW(L"Quiz Math");

    SMALL_RECT winTiny; winTiny.Left = 0; winTiny.Top = 0; winTiny.Right = 0; winTiny.Bottom = 0;
    SetConsoleWindowInfo(hsal, TRUE, &winTiny);

    CONSOLE_FONT_INFOEX cfi; memset(&cfi, 0, sizeof(cfi)); cfi.cbSize = sizeof(CONSOLE_FONT_INFOEX);
    cfi.dwFontSize.Y = alto_fuente; cfi.FontFamily = FF_DONTCARE; cfi.FontWeight = FW_NORMAL;
    wcsncpy_s(cfi.FaceName, fuente, _TRUNCATE);
    SetCurrentConsoleFontEx(hsal, FALSE, &cfi);

    COORD buf; buf.X = (SHORT)columnas; buf.Y = (SHORT)filas;
    SetConsoleScreenBufferSize(hsal, buf);

    SMALL_RECT win; win.Left = 0; win.Top = 0; win.Right = (SHORT)(columnas - 1); win.Bottom = (SHORT)(filas - 1);
    SetConsoleWindowInfo(hsal, TRUE, &win);

    unsigned long modo = 0; GetConsoleMode(hent, &modo);
    modo &= ~ENABLE_QUICK_EDIT_MODE;
    modo |= ENABLE_EXTENDED_FLAGS | ENABLE_PROCESSED_INPUT;
    SetConsoleMode(hent, modo);

    ocultar_cursor();
}

void vaciar_entrada() {
    HANDLE hin = GetStdHandle(STD_INPUT_HANDLE);
    FlushConsoleInputBuffer(hin);
    while (_kbhit()) _getch();
}

char SPRITE_JUGADOR = char(254);
char SPRITE_ENEMIGO = 'X';

const char GL_MURO = char(219); // █
const char GL_PISO = char(176); // ░
const char GL_PASILLO = char(177); // ▒
const char GL_BARANDA = char(186); // ║
const char GL_SEP = char(205); // ═

//Colores
const int COL_DEF = 7;
const int COL_APAG = 8;
const int COL_MURO = 8;
const int COL_PISO = 7;
const int COL_JUG = 10;
const int COL_ENE = 12;
const int COL_LLAVE = 11;
const int COL_SAL = 14;
const int COL_HUD = 15;
const int COL_ALI = 13;

struct Pos { int x; int y; Pos() :x(0), y(0) {} Pos(int a, int b) :x(a), y(b) {} bool operator==(const Pos& o)const { return x == o.x && y == o.y; } bool operator!=(const Pos& o)const { return !(*this == o); } };
struct CeldaVisible { char ch; int color; };

int entero_aleatorio(int m) { if (m <= 0) return 0; return rand() % m; }

void mezclar_enteros(vector<int>& v) {
    int i = (int)v.size() - 1;
    while (i > 0) {
        int j = entero_aleatorio(i + 1);
        int tmp = v[i]; v[i] = v[j]; v[j] = tmp;
        i--;
    }
}
void mezclar_pos(vector<Pos>& v) {
    int i = (int)v.size() - 1;
    while (i > 0) {
        int j = entero_aleatorio(i + 1);
        Pos tmp = v[i]; v[i] = v[j]; v[j] = tmp;
        i--;
    }
}
