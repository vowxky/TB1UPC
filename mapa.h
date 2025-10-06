#pragma once
#include "util.h"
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