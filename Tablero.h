#ifndef TABLERO_H
#define TABLERO_H

#include <vector>
#include <string>
#include <iostream>
#include "Pieza.h"

using namespace std;

class Tablero {
public:
    vector<vector<Pieza*>> casillas;

    Tablero();
    ~Tablero();

    void mostrar();
    Pieza* getPieza(const string& pos);
    bool mover(const string& desde, const string& hasta);

    bool estaEnJaque(bool esBlanco);
    bool tieneMovimientoLegal(bool esBlanco);

private:
    pair<int,int> encontrarRey(bool esBlanco);
};

#endif
