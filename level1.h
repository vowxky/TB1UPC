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

class Mapa {
    vector<string> celdas;
    vector<Pos> candidatos_llave;

    void borde() {
        int y = 0; while (y < alto) { celdas[y][0] = '#'; celdas[y][ancho - 1] = '#'; y++; }
        int x = 0; while (x < ancho) { celdas[0][x] = '#'; celdas[alto - 1][x] = '#'; x++; }
    }
    void llenar_puntos() {
        int y = 1; while (y < alto - 1) { int x = 1; while (x < ancho - 1) { if (celdas[y][x] == ' ') celdas[y][x] = '.'; x++; } y++; }
    }
    void sala(int x, int y, int w, int h, bool puerta_hacia_mitad) {
        int j = 0; while (j < h) {
            int i = 0; while (i < w) {
                int X = x + i, Y = y + j;
                if (X > 0 && Y > 0 && X < ancho - 1 && Y < alto - 1) {
                    bool es_borde = (i == 0 || j == 0 || i == w - 1 || j == h - 1);
                    celdas[Y][X] = es_borde ? '#' : ' ';
                }
                i++;
            } j++;
        }
        int midy = alto / 2, px = x + w / 2, py = puerta_hacia_mitad ? (y + h - 1) : y;
        if (puerta_hacia_mitad && py < midy) py = y + h - 1;
        if (!puerta_hacia_mitad && py > midy) py = y;
        celdas[py][px] = '.';

        j = 2; while (j < h - 2) { int i = 2; while (i < w - 2) { if (celdas[y + j][x + i] == ' ') candidatos_llave.push_back(Pos(x + i, y + j)); i += 3; } j += 2; }
        j = 1; while (j < h - 1) { if (celdas[y + j][x + 1] == ' ') celdas[y + j][x + 1] = ':'; j++; }
        j = 1; while (j < h - 1) { if (celdas[y + j][x + w - 2] == ' ') celdas[y + j][x + w - 2] = ':'; j++; }
    }
    void colocar_llaves_aleatorio(int nllaves) {
        mezclar_pos(candidatos_llave);
        int n = (int)candidatos_llave.size();
        if (nllaves < n) n = nllaves;
        int i = 0;
        while (i < n) { Pos p = candidatos_llave[i]; if (celdas[p.y][p.x] == '.' || celdas[p.y][p.x] == ' ') celdas[p.y][p.x] = 'S'; i++; }
        while (i < (int)candidatos_llave.size()) { Pos p = candidatos_llave[i]; if (celdas[p.y][p.x] == ' ') celdas[p.y][p.x] = '.'; i++; }
        candidatos_llave.clear();
    }
    void colocar_aliados_aleatorio(int nali) {
        if (nali <= 0) return;
        vector<Pos> cand;
        int y = 1; while (y < alto - 1) { int x = 1; while (x < ancho - 1) { if (celdas[y][x] == '.') cand.push_back(Pos(x, y)); x++; } y++; }
        if ((int)cand.size() == 0) return;
        mezclar_pos(cand);
        int n = nali; if (n > (int)cand.size()) n = (int)cand.size();
        int i = 0; while (i < n) { Pos p = cand[i]; celdas[p.y][p.x] = 'A'; i++; }
    }
    void construir_nivel1() {
        int y = 0; while (y < alto) { celdas[y].assign(ancho, ' '); y++; }
        borde();
        int cy = alto / 2;
        int x = 1; while (x < ancho - 1) { celdas[cy][x] = '.'; x++; }
        int bx = 6; while (bx < ancho - 22) { sala(bx, 3, 14, 7, true); sala(bx, alto - 3 - 7, 14, 7, false); bx += 16; }
        x = 12; while (x < ancho - 12) { int yy = cy - 2; while (yy <= cy + 2) { if (celdas[yy][x] == '.') celdas[yy][x] = '#'; yy++; } x += 10; }
        bx = 6; while (bx < ancho - 22) {
            int px = bx + 7, y1 = cy - 1, y2 = cy + 1;
            while (y1 > 2) { if (celdas[y1][px] != '#') celdas[y1][px] = '.'; y1--; }
            while (y2 < alto - 2) { if (celdas[y2][px] != '#') celdas[y2][px] = '.'; y2++; }
            bx += 16;
        }
        celdas[cy][2] = 'P';
        celdas[cy][ancho - 3] = '>';
        celdas[cy][ancho / 3] = 'E';
        llenar_puntos(); colocar_llaves_aleatorio(LLAVES_NIVEL1); colocar_aliados_aleatorio(ALIADOS_N1);
    }
    void construir_nivel2() {
        int y = 0; while (y < alto) { celdas[y].assign(ancho, ' '); y++; }
        borde();
        int cy = alto / 2;
        int x = 1; while (x < ancho - 1) { celdas[cy][x] = '.'; x++; }
        int bx = 4; while (bx < ancho - 18) { sala(bx, 2, 12, 8, true); sala(bx, alto - 2 - 8, 12, 8, false); bx += 13; }
        x = 10; while (x < ancho - 10) { int yy = cy - 1; while (yy <= cy + 1) { if (celdas[yy][x] == '.') celdas[yy][x] = '#'; yy++; } x += 8; }
        bx = 4; while (bx < ancho - 18) {
            int px = bx + 6, y1 = cy - 1, y2 = cy + 1;
            while (y1 > 1) { if (celdas[y1][px] != '#') celdas[y1][px] = '.'; y1--; }
            while (y2 < alto - 1) { if (celdas[y2][px] != '#') celdas[y2][px] = '.'; y2++; }
            bx += 13;
        }
        celdas[cy][2] = 'P';
        celdas[cy][ancho - 3] = '>';
        celdas[cy][ancho / 4] = 'E';
        llenar_puntos(); colocar_llaves_aleatorio(LLAVES_NIVEL2); colocar_aliados_aleatorio(ALIADOS_N2);
    }
    void construir_nivel3() {
        int y = 0; while (y < alto) { celdas[y].assign(ancho, ' '); y++; }
        borde();

        int cy = alto / 2, cx = ancho / 2;

        int x = 1; while (x < ancho - 1) { celdas[cy][x] = '.'; x++; }
        y = 1; while (y < alto - 1) { celdas[y][cx] = '.'; y++; }

        sala(5, 3, 14, 9, true);               
        sala(ancho - 19, 3, 14, 9, true);       
        sala(5, alto - 12, 14, 9, false);      
        sala(ancho - 19, alto - 12, 14, 9, false);
        sala(cx - 7, 3, 14, 8, true);            
        sala(cx - 7, alto - 11, 14, 8, false);   

        int bx = 5;
        while (bx < ancho - 18) {
            int px = bx + 7, y1 = cy - 1, y2 = cy + 1;
            while (y1 > 1) { if (celdas[y1][px] != '#') celdas[y1][px] = '.'; y1--; }
            while (y2 < alto - 1) { if (celdas[y2][px] != '#') celdas[y2][px] = '.'; y2++; }
            bx += (ancho - 38) / 3;
        }

        celdas[cy][2] = 'P';
        celdas[cy][ancho - 3] = '>';
        celdas[cy][ancho / 5] = 'E';

        llenar_puntos();
        colocar_llaves_aleatorio(LLAVES_NIVEL3);
        colocar_aliados_aleatorio(ALIADOS_N3);
    }


public:
    int ancho, alto;

    Mapa(int w, int h) { ancho = w; alto = h; celdas.assign(alto, string(ancho, ' ')); }
    void construir(int nivel) {
        candidatos_llave.clear();
        if (nivel == 1) construir_nivel1();
        else if (nivel == 2) construir_nivel2();
        else construir_nivel3();
    }
    char obtener(int x, int y) const { if (x < 0 || y < 0 || x >= ancho || y >= alto) return '#'; return celdas[y][x]; }
    void poner(int x, int y, char c) { if (x <= 0 || y <= 0 || x >= ancho - 1 || y >= alto - 1) return; celdas[y][x] = c; }
    bool es_muro(char c) const { return c == '#' || c == ':'; }
    bool camina(int x, int y) const { return !es_muro(obtener(x, y)); }
    Pos buscar(char c) const {
        int y = 0; while (y < alto) { int x = 0; while (x < ancho) { if (celdas[y][x] == c) return Pos(x, y); x++; } y++; }
        return Pos(-1, -1);
    }
};

class Entidad { protected: Pos pos; public: Entidad(Pos p) :pos(p) {} Pos posicion()const { return pos; } void fijar_pos(Pos p) { pos = p; } };

class Jugador : public Entidad {
    int lento_hasta;
public:
    Jugador(Pos p) :Entidad(p) { lento_hasta = 0; }
    void penalizar(int hasta) { if (hasta > lento_hasta) lento_hasta = hasta; }
    bool mover(int dx, int dy, const Mapa& m) { Pos n(pos.x + dx, pos.y + dy); if (m.camina(n.x, n.y)) { pos = n; return true; } return false; }
};

class Enemigo : public Entidad {
    int lento_hasta;
public:
    Enemigo(Pos p) :Entidad(p) { lento_hasta = 0; }
    bool puede_mover(int cuadro) const { return cuadro >= lento_hasta; }
    void perseguir(const Mapa& m, const Pos& t) {
        int dx = t.x - pos.x, dy = t.y - pos.y; int adx = dx > 0 ? dx : -dx, ady = dy > 0 ? dy : -dy;
        if (adx >= ady) {
            int sx = (dx > 0) ? 1 : -1; if (adx > 0 && m.camina(pos.x + sx, pos.y)) pos.x += sx;
            else { int sy = (dy > 0) ? 1 : -1; if (ady > 0 && m.camina(pos.x, pos.y + sy)) pos.y += sy; }
        }
        else {
            int sy = (dy > 0) ? 1 : -1; if (ady > 0 && m.camina(pos.x, pos.y + sy)) pos.y += sy;
            else { int sx = (dx > 0) ? 1 : -1; if (adx > 0 && m.camina(pos.x + sx, pos.y)) pos.x += sx; }
        }
    }
};

struct Pregunta { const char* enunciado; const char* respuesta; };

vector<Pregunta> BANCO_NIVEL1 = {
    {"5 + 8 = ?","13"},{"12 - 7 = ?","5"},{"3 x 4 = ?","12"},{"20 / 4 = ?","5"},
    {"15% de 100 = ?","15"},{"2^3 = ?","8"},{"Raiz de 16 = ?","4"},{"10 x 10 = ?","100"},
    {"50 / 2 = ?","25"},{"7 + 6 = ?","13"}
};
vector<Pregunta> BANCO_NIVEL2 = {
    {"3x + 5 = 20, x = ?","5"},{"2x - 8 = 12, x = ?","10"},{"25% de 200 = ?","50"},
    {"5^2 + 3^2 = ?","34"},{"(8 + 2) x 3 = ?","30"},{"Raiz de 81 = ?","9"},
    {"15 x 4 - 10 = ?","50"},{"100 / 5 + 8 = ?","28"},{"4x = 36, x = ?","9"},
    {"18 - 3 x 2 = ?","12"},{"30% de 150 = ?","45"},{"d/dx(x^2) = ?","2x"}
};
vector<Pregunta> BANCO_NIVEL3 = {
    {"Integral de 2x dx = ?","x^2"},{"Sen(90°) = ?","1"},{"Log base 10 de 100 = ?","2"},
    {"5! = ?","120"},{"2^10 = ?","1024"},{"Hipotenusa: catetos 3 y 4 = ?","5"},
    {"15% de 80 + 20 = ?","32"},{"(x+2)^2 expandido = ?","x^2+4x+4"},
    {"Derivada de 3x^3 = ?","9x^2"},{"3x^2 - 12 = 0, x positivo = ?","2"},
    {"Raiz cubica de 27 = ?","3"},{"Pi redondeado a 2 decimales = ?","3.14"}
};

string normalizar(string s) {
    s.erase(remove_if(s.begin(), s.end(), [](unsigned char c) {return isspace(c) != 0;}), s.end());
    int i = 0; while (i < (int)s.size()) { s[i] = (char)tolower((unsigned char)s[i]); i++; }
    return s;
}
bool es_numero(const string& s) { if (s.empty())return false; char* fin = 0; errno = 0; strtod(s.c_str(), &fin); return errno == 0 && fin && *fin == '\0'; }
bool num_igual(const string& a, const string& b) { char* ea = 0; char* eb = 0; double da = strtod(a.c_str(), &ea), db = strtod(b.c_str(), &eb); if (ea && *ea == '\0' && eb && *eb == '\0') return fabs(da - db) < 1e-9; return false; }

class GestorPreguntas {
    int indice;
    vector<int> orden;
    vector<Pregunta>* banco;
public:
    GestorPreguntas() { indice = 0; banco = 0; }
    void fijar_nivel(int nivel) {
        if (nivel == 1) banco = &BANCO_NIVEL1; else if (nivel == 2) banco = &BANCO_NIVEL2; else banco = &BANCO_NIVEL3;
        indice = 0; int n = (int)banco->size(); orden.resize(n);
        int i = 0; while (i < n) { orden[i] = i; i++; }
        mezclar_enteros(orden);
    }
    const Pregunta& actual() const { return (*banco)[orden[indice % (int)banco->size()]]; }
    bool validar(const string& entrada) const {
        string a = normalizar(entrada), b = normalizar(actual().respuesta);
        if (es_numero(a) && es_numero(b)) return num_igual(a, b);
        return a == b;
    }
    void siguiente() { indice = (indice + 1) % (int)banco->size(); }
};

class Juego {
    Mapa mapa;
    Jugador jugador;
    vector<Enemigo> enemigos;
    GestorPreguntas preguntas;

    int columnas, filas;
    int fps, cuadro;
    int tiempo_seg, llaves, requeridas;
    bool habilitar_salida, corriendo, gano, perdio;
    int nivel_actual;
    bool siguiente_nivel;

    int periodo_jug, periodo_ene, ultimo_eje;
    bool enter_anterior;

    int cargas_aliado;
    bool aliado_activo;
    int aliado_hasta;

    int ORIGEN_Y;

    vector<char> ultimo_char;
    vector<int>  ultimo_color;
    vector<char> marca_sucia;
    vector<Pos>  sucias;

    string hud_linea;
    string quiz_l1, quiz_l2;
    bool hud_sucia, quiz_sucia;

public:
    Juego() : mapa(84, 28), jugador(Pos(0, 0)) {
        ORIGEN_Y = 2;
        columnas = (mapa.ancho > 100) ? mapa.ancho : 100;
        filas = ORIGEN_Y + mapa.alto + 4;

        fps = 60; cuadro = 0; tiempo_seg = 90; llaves = 0; requeridas = 3;
        habilitar_salida = false; corriendo = true; gano = false; perdio = false;
        nivel_actual = 1; siguiente_nivel = false;
        periodo_jug = 4; periodo_ene = 8; ultimo_eje = 0; enter_anterior = false;

        cargas_aliado = 0; aliado_activo = false; aliado_hasta = 0;

        ultimo_char.assign(mapa.ancho * mapa.alto, '\0');
        ultimo_color.assign(mapa.ancho * mapa.alto, -1);
        marca_sucia.assign(mapa.ancho * mapa.alto, 0);

        hud_sucia = true; quiz_sucia = false;

        srand((unsigned int)time(0));
    }

    void iniciar() { iniciar_nivel(1); marcar_todo_sucio(); volcar(); }

    void bucle() {
        while (corriendo) {
            intro();
            if (!corriendo) break;
            while (corriendo && !gano && !perdio && !siguiente_nivel) {
                actualizar();
                volcar();
                Sleep(1000 / (fps > 0 ? fps : 60));
                cuadro++;
            }
            if (siguiente_nivel && nivel_actual == 1) {
                transicion("Nivel 1 completado. Preparando Nivel 2...");
                iniciar_nivel(2); gano = false; perdio = false;
            }
            else if (siguiente_nivel && nivel_actual == 2) {
                transicion("Nivel 2 completado. Desafio final: Nivel 3...");
                iniciar_nivel(3); gano = false; perdio = false;
            }
            else break;
        }
        final();
    }

    int cols()const { return columnas; }
    int rows()const { return filas; }

private:
    int idx(int x, int y) const { return y * mapa.ancho + x; }

    CeldaVisible ver_en(int x, int y) const {
        Pos p = jugador.posicion();
        if (p.x == x && p.y == y) return CeldaVisible{ SPRITE_JUGADOR, COL_JUG };
        int i = 0; while (i < (int)enemigos.size()) { Pos e = enemigos[i].posicion(); if (e.x == x && e.y == y) return CeldaVisible{ SPRITE_ENEMIGO, COL_ENE }; i++; }
        char t = mapa.obtener(x, y);
        if (t == '#') return CeldaVisible{ (char)GL_MURO, COL_MURO };
        if (t == '.') return CeldaVisible{ (char)GL_PASILLO, COL_APAG };
        if (t == ':') return CeldaVisible{ (char)GL_BARANDA, COL_APAG };
        if (t == 'S') return CeldaVisible{ 'S', COL_LLAVE };
        if (t == 'A') return CeldaVisible{ 'A', COL_ALI };
        if (t == '>') return CeldaVisible{ '>', COL_SAL };
        return CeldaVisible{ (char)GL_PISO, COL_PISO };
    }

    void marcar_sucio(int x, int y) {
        if (x < 0 || y < 0 || x >= mapa.ancho || y >= mapa.alto) return;
        int i = idx(x, y); if (!marca_sucia[i]) { marca_sucia[i] = 1; sucias.push_back(Pos(x, y)); }
    }

    void marcar_todo_sucio() {
        sucias.clear();
        int y = 0; while (y < mapa.alto) { int x = 0; while (x < mapa.ancho) { marcar_sucio(x, y); x++; } y++; }
        hud_sucia = true; quiz_sucia = true;
    }

    void rellenar_linea(int fila, const string& s) {
        ir_a(0, fila); cambiar_color(COL_HUD);
        cout << s; int i = (int)s.size(); while (i < columnas) { cout.put(' '); i++; }
        cambiar_color(COL_DEF);
    }

    void separador(int fila) {
        ir_a(0, fila); int i = 0; while (i < columnas) { cout.put((char)GL_SEP); i++; }
    }

    void escribir_hud(int tiempo, int ll, int req, int dist, int lvl) {
        string s;
        s.reserve(96);

        s += "NIVEL:";   s += to_string(lvl);
        s += "  Tiempo:"; s += to_string(tiempo);
        s += "  Llaves:"; s += to_string(ll);
        s += "/";         s += to_string(req);
        s += "  DistE:";  s += to_string(dist);
        s += "  Aliados:"; s += to_string(cargas_aliado);

        if (aliado_activo) {
            int rest = (aliado_hasta > cuadro) ? (aliado_hasta - cuadro + fps - 1) / fps : 0;
            s += " (ON "; s += to_string(rest); s += "s)";
        }
        else {
            s += " (Q activar)";
        }

        if (s != hud_linea) { hud_linea = s; hud_sucia = true; }
    }

    void mostrar_quiz(int segs, const char* enun, const string& entrada) {
        string sa;
        sa.reserve(32);
        sa += "("; sa += to_string(segs); sa += "s) ";
        sa += enun;

        string sb;
        sb.reserve(2 + entrada.size());
        sb += "> ";
        sb += entrada;

        if (sa != quiz_l1 || sb != quiz_l2) { quiz_l1 = sa; quiz_l2 = sb; quiz_sucia = true; }
    }

    void limpiar_quiz() { if (!quiz_l1.empty() || !quiz_l2.empty()) { quiz_l1.clear(); quiz_l2.clear(); quiz_sucia = true; } }

    void volcar() {
        if (hud_sucia) { rellenar_linea(0, hud_linea); separador(1); hud_sucia = false; }
        if (quiz_sucia) { int y = ORIGEN_Y + mapa.alto + 1; rellenar_linea(y, quiz_l1); rellenar_linea(y + 1, quiz_l2); quiz_sucia = false; }

        int k = 0; while (k < (int)sucias.size()) {
            Pos c = sucias[k];
            CeldaVisible vis = ver_en(c.x, c.y);
            int i = idx(c.x, c.y);
            if (ultimo_char[i] != vis.ch || ultimo_color[i] != vis.color) {
                ir_a(c.x, ORIGEN_Y + c.y); cambiar_color(vis.color); cout.put(vis.ch); cambiar_color(COL_DEF);
                ultimo_char[i] = vis.ch; ultimo_color[i] = vis.color;
            }
            marca_sucia[i] = 0; k++;
        }
        sucias.clear();
        cout.flush();
    }

    enum ResultadoQuiz { CORRECTO, INCORRECTO, TIEMPO, ABORTADO };

    ResultadoQuiz preguntar_modal(const Pregunta& q, int segundos) {
        vaciar_entrada(); string entrada;
        int ticks_total = segundos * 100;
        int ultimo_seg_mostrado = -1;

        while (ticks_total >= 0) {
            int segs_rest = ticks_total / 100;
            if (segs_rest != ultimo_seg_mostrado) {
                mostrar_quiz(segs_rest, q.enunciado, entrada);
                ultimo_seg_mostrado = segs_rest;
                volcar();
            }

            int pasos = 0;
            while (pasos < 5) {
                if (_kbhit()) {
                    int k = _getch();
                    if (k == 27) { limpiar_quiz(); return ABORTADO; }
                    if (k == 8) { if (!entrada.empty()) entrada.pop_back(); mostrar_quiz(segs_rest, q.enunciado, entrada); volcar(); }
                    else if (k == 13 || k == 10) {
                        bool ok = preguntas.validar(entrada);
                        limpiar_quiz();
                        return ok ? CORRECTO : INCORRECTO;
                    }
                    else if (k >= 32 && k <= 126) {
                        entrada.push_back((char)k);
                        mostrar_quiz(segs_rest, q.enunciado, entrada); volcar();
                    }
                }
                Sleep(10);
                pasos++;
            }
            ticks_total -= 5;
        }
        limpiar_quiz();
        return TIEMPO;
    }

    void generar_enemigos(int nivel) {
        enemigos.clear();
        Pos base = mapa.buscar('E');
        if (base.x < 0) base = jugador.posicion();

        int n = (nivel == 1) ? ENEMIGOS_N1 : (nivel == 2 ? ENEMIGOS_N2 : ENEMIGOS_N3);

        vector<Pos> cand;
        int y = 1; while (y < mapa.alto - 1) {
            int x = 1; while (x < mapa.ancho - 1) {
                if (mapa.camina(x, y)) {
                    int d = abs(x - jugador.posicion().x) + abs(y - jugador.posicion().y);
                    if (d >= 10) cand.push_back(Pos(x, y));
                }
                x++;
            }
            y++;
        }
        mezclar_pos(cand);

        if ((int)enemigos.size() < n && mapa.camina(base.x, base.y)) enemigos.push_back(Enemigo(base));
        int i = 0;
        while ((int)enemigos.size() < n && i < (int)cand.size()) {
            bool ok = true;
            int j = 0; while (j < (int)enemigos.size()) {
                if (enemigos[j].posicion().x == cand[i].x && enemigos[j].posicion().y == cand[i].y) { ok = false; break; }
                j++;
            }
            if (ok) enemigos.push_back(Enemigo(cand[i]));
            i++;
        }
        if ((int)enemigos.size() == 0) enemigos.push_back(Enemigo(base));
    }

    void iniciar_nivel(int nivel) {
        nivel_actual = nivel; siguiente_nivel = false;
        mapa.construir(nivel); preguntas.fijar_nivel(nivel);
        jugador.fijar_pos(mapa.buscar('P'));
        generar_enemigos(nivel);

        llaves = 0;
        cargas_aliado = 0; aliado_activo = false; aliado_hasta = 0;

        if (nivel == 1) { requeridas = LLAVES_NIVEL1; tiempo_seg = 90; }
        else if (nivel == 2) { requeridas = LLAVES_NIVEL2; tiempo_seg = 120; }
        else { requeridas = LLAVES_NIVEL3; tiempo_seg = 150; }
        habilitar_salida = false; cuadro = 0;

        fill(ultimo_char.begin(), ultimo_char.end(), '\0');
        fill(ultimo_color.begin(), ultimo_color.end(), -1);
        fill(marca_sucia.begin(), marca_sucia.end(), 0);
        marcar_todo_sucio(); volcar();

        cambiar_color(COL_HUD);
        ir_a(0, ORIGEN_Y + mapa.alto + 1);
        const char* msg = "1=ASCII  2=CP437  |  Q=Aliado  |  ESC=salir  |  ENTER en 'S' para responder";
        cout << msg; int pad = (int)strlen(msg); while (pad < columnas) { cout.put(' '); pad++; }
        cambiar_color(COL_DEF);
        cout.flush();
    }

    void intro() {
        cambiar_color(COL_HUD);
        ir_a(0, 0);
        cout << "NIVEL " << nivel_actual << " - Recoje 'S' (llaves) y 'A' (aliados). Llega a '>'. WASD mover. ENTER responder. Q activa aliado";
        int len = (int)strlen("NIVEL   -") + 60;
        while (len < columnas) { cout.put(' '); len++; }
        cambiar_color(COL_DEF);
        separador(1);

        marcar_todo_sucio(); volcar();

        cambiar_color(COL_HUD);
        ir_a(0, ORIGEN_Y + mapa.alto + 1);
        const char* s = "Pulsa ENTER para comenzar | ESC para salir";
        cout << s; int pad = (int)strlen(s); while (pad < columnas) { cout.put(' '); pad++; }
        cambiar_color(COL_DEF);
        cout.flush();

        vaciar_entrada();
        bool listo = false;
        while (!listo) {
            if (_kbhit()) { int k = _getch(); if (k == 13) listo = true; if (k == 27) { corriendo = false; listo = true; } }
            Sleep(10);
        }
        ir_a(0, ORIGEN_Y + mapa.alto + 1); int i = 0; while (i < columnas) { cout.put(' '); i++; }
        cout.flush();
    }

    void transicion(const char* msg) {
        cambiar_color(COL_HUD); ir_a(0, ORIGEN_Y + mapa.alto / 2); cout << msg;
        int n = (int)strlen(msg); while (n < columnas) { cout.put(' '); n++; } cambiar_color(COL_DEF);
        cout.flush();
        Sleep(1500);
        int y = 0; while (y < filas) { ir_a(0, y); int x = 0; while (x < columnas) { cout.put(' '); x++; } y++; }
        cout.flush();
    }

    void actualizar() {
        if (cuadro % fps == 0) { if (tiempo_seg > 0) tiempo_seg--; else { perdio = true; corriendo = false; return; } }

        if (aliado_activo && cuadro >= aliado_hasta) aliado_activo = false;

        Pos p0 = jugador.posicion();

        if (tecla('1')) { SPRITE_JUGADOR = '@'; SPRITE_ENEMIGO = 'X'; }
        if (tecla('2')) { SPRITE_JUGADOR = '\x01'; SPRITE_ENEMIGO = '\x0F'; }

        int dx = 0, dy = 0; if (tecla('W')) dy = -1; if (tecla('S')) dy = +1; if (tecla('A')) dx = -1; if (tecla('D')) dx = +1;
        if (dx && dy) { if (ultimo_eje == 1) dy = 0; else if (ultimo_eje == 2) dx = 0; else dy = 0; }
        if ((dx || dy) && (cuadro % periodo_jug == 0)) {
            bool movio = jugador.mover(dx, dy, mapa);
            if (movio) { ultimo_eje = (dx != 0) ? 1 : 2; marcar_sucio(p0.x, p0.y); Pos p1t = jugador.posicion(); marcar_sucio(p1t.x, p1t.y); }
        }

        Pos p_pick = jugador.posicion();
        if (mapa.obtener(p_pick.x, p_pick.y) == 'A') {
            mapa.poner(p_pick.x, p_pick.y, '.'); marcar_sucio(p_pick.x, p_pick.y);
            cargas_aliado++; Beep(1200, 40);
        }

        if (tecla('Q') && !aliado_activo && cargas_aliado > 0) {
            aliado_activo = true;
            aliado_hasta = cuadro + 5 * fps;
            Beep(1000, 50);
        }

        bool enter_ahora = tecla(VK_RETURN);
        if (enter_ahora && !enter_anterior) {
            Pos p = jugador.posicion();
            if (mapa.obtener(p.x, p.y) == 'S') {
                ResultadoQuiz r = preguntar_modal(preguntas.actual(), 10);
                preguntas.siguiente();
                if (r == CORRECTO) {
                    mapa.poner(p.x, p.y, '.'); marcar_sucio(p.x, p.y);
                    llaves++;
                    Beep(880, 40);
                }
                else if (r == INCORRECTO || r == TIEMPO) {
                    Beep(330, 40);
                }
                else if (r == ABORTADO) {
                    corriendo = false; return;
                }
                vaciar_entrada();
            }
        }
        enter_anterior = enter_ahora;

        if (tecla(VK_ESCAPE)) { corriendo = false; return; }

        if (cuadro % periodo_ene == 0) {
            int i = 0; while (i < (int)enemigos.size()) {
                Pos e0 = enemigos[i].posicion();
                if (enemigos[i].puede_mover(cuadro)) enemigos[i].perseguir(mapa, jugador.posicion());
                Pos e1 = enemigos[i].posicion();
                if (e0.x != e1.x || e0.y != e1.y) { marcar_sucio(e0.x, e0.y); marcar_sucio(e1.x, e1.y); }
                i++;
            }
        }

        if (aliado_activo) {
            int vict = -1;
            Pos pj = jugador.posicion();
            int i = 0; while (i < (int)enemigos.size()) {
                Pos e = enemigos[i].posicion();
                int d = abs(pj.x - e.x) + abs(pj.y - e.y);
                if (d <= 1) { vict = i; break; }
                i++;
            }
            if (vict != -1) {
                Pos ep = enemigos[vict].posicion();
                marcar_sucio(ep.x, ep.y);
                enemigos.erase(enemigos.begin() + vict);
                aliado_activo = false;
                if (cargas_aliado > 0) cargas_aliado--;
                Beep(700, 60);
            }
        }

        Pos p1 = jugador.posicion();
        int i = 0; while (i < (int)enemigos.size()) { if (p1 == enemigos[i].posicion()) { perdio = true; corriendo = false; } i++; }
        if (!corriendo) return;

        if (!habilitar_salida && llaves >= requeridas) habilitar_salida = true;
        if (habilitar_salida && mapa.obtener(p1.x, p1.y) == '>') {
            if (nivel_actual < 3) siguiente_nivel = true; else { gano = true; corriendo = false; }
        }

        int minDist = 9999;
        i = 0; while (i < (int)enemigos.size()) {
            Pos e = enemigos[i].posicion();
            int d = abs(p1.x - e.x) + abs(p1.y - e.y);
            if (d < minDist) minDist = d;
            i++;
        }
        if ((int)enemigos.size() == 0) minDist = 0;
        escribir_hud(tiempo_seg, llaves, requeridas, minDist, nivel_actual);
    }

    void final() {
        int y = ORIGEN_Y + mapa.alto + 1; ir_a(0, y); int i = 0; while (i < columnas) { cout.put(' '); i++; }
        ir_a(0, y); cambiar_color(COL_HUD);
        if (gano && nivel_actual == 3) cout << "[VICTORIA] Completaste los 3 niveles. Llaves:" << llaves << "/" << requeridas << "  Tiempo:" << tiempo_seg << "s";
        else if (perdio) cout << "[DERROTA] Atrapado o tiempo agotado en Nivel " << nivel_actual << ".";
        else cout << "[SALIDA]";
        cambiar_color(COL_DEF); ir_a(0, y + 2); cout << "Pulsa una tecla para salir."; cout.flush(); _getch();
        cout << "Pulsa ENTER para salir."; cout.flush();
        while (true) { if (_kbhit() && _getch() == 13) break; Sleep(10); }
    }
};