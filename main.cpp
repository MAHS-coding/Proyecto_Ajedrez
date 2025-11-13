#include <iostream>
#include <string>
#include "Tablero.h"

int main(){
    Tablero t;
    bool turnoBlancas = true;
    std::string desde, hasta;

    std::cout << "=== Ajedrez en C++ ===\n";

    while(true){
        t.mostrar();

        if(t.estaEnJaque(turnoBlancas)){
            if(!t.tieneMovimientoLegal(turnoBlancas)){
                std::cout << (turnoBlancas ? "Negras" : "Blancas") << " ganan por jaque mate!\n";
                break;
            } else {
                std::cout << "Jaque!\n";
            }
        } else if(!t.tieneMovimientoLegal(turnoBlancas)){
            std::cout << "Empate por ahogado!\n";
            break;
        }

        std::cout << "Turno de " << (turnoBlancas ? "blancas" : "negras") << "\n";
        std::cout << "Mover (ejemplo: e2 e4) o 'salir': ";
        std::cin >> desde;
        if(desde == "salir") break;
        std::cin >> hasta;

        if(!t.mover(desde,hasta)){
            std::cout << "Movimiento inválido. Intenta de nuevo.\n";
        } else {
            turnoBlancas = !turnoBlancas;
        }
    }

    return 0;
}
