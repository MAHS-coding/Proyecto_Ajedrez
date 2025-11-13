#include "Pieza.h"
#include <cmath>

// Aquí se pueden definir las clases concretas de las piezas

class Peon : public Pieza {
public:
    Peon(bool color) : Pieza(color ? 'P' : 'p', color) {}
    bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) override {
        int dir = esBlanca ? -1 : 1;
        if (desdeY == hastaY) {
            if (hastaX - desdeX == dir) return true; // avanzar 1
            if ((esBlanca && desdeX == 6) || (!esBlanca && desdeX == 1))
                if (hastaX - desdeX == 2*dir) return true; // avanzar 2 desde inicio
        } else if (abs(hastaY - desdeY) == 1 && hastaX - desdeX == dir) {
            return true; // captura diagonal (solo chequea movimiento)
        }
        return false;
    }
};

class Torre : public Pieza {
public:
    Torre(bool color) : Pieza(color ? 'T' : 't', color) {}
    bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) override {
        return desdeX == hastaX || desdeY == hastaY;
    }
};

class Alfil : public Pieza {
public:
    Alfil(bool color) : Pieza(color ? 'A' : 'a', color) {}
    bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) override {
        return abs(hastaX - desdeX) == abs(hastaY - desdeY);
    }
};

class Caballo : public Pieza {
public:
    Caballo(bool color) : Pieza(color ? 'C' : 'c', color) {}
    bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) override {
        int dx = abs(hastaX - desdeX);
        int dy = abs(hastaY - desdeY);
        return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
    }
};

class Reina : public Pieza {
public:
    Reina(bool color) : Pieza(color ? 'Q' : 'q', color) {}
    bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) override {
        return desdeX == hastaX || desdeY == hastaY || abs(hastaX - desdeX) == abs(hastaY - desdeY);
    }
};

class Rey : public Pieza {
public:
    Rey(bool color) : Pieza(color ? 'K' : 'k', color) {}
    bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) override {
        int dx = abs(hastaX - desdeX);
        int dy = abs(hastaY - desdeY);
        return dx <= 1 && dy <= 1;
    }
};
