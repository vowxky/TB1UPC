#pragma once
#include "util.h"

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
