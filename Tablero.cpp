#include "Tablero.h"
#include "Pieza.h"
#include <cctype>

Tablero::Tablero() {
    casillas.resize(8, vector<Pieza*>(8, nullptr));

    // Inicializar peones
    for(int i=0;i<8;i++){
        casillas[1][i] = new Peon(false);
        casillas[6][i] = new Peon(true);
    }

    // Torres
    casillas[0][0] = new Torre(false);
    casillas[0][7] = new Torre(false);
    casillas[7][0] = new Torre(true);
    casillas[7][7] = new Torre(true);

    // Caballos
    casillas[0][1] = new Caballo(false);
    casillas[0][6] = new Caballo(false);
    casillas[7][1] = new Caballo(true);
    casillas[7][6] = new Caballo(true);

    // Alfiles
    casillas[0][2] = new Alfil(false);
    casillas[0][5] = new Alfil(false);
    casillas[7][2] = new Alfil(true);
    casillas[7][5] = new Alfil(true);

    // Reinas
    casillas[0][3] = new Reina(false);
    casillas[7][3] = new Reina(true);

    // Reyes
    casillas[0][4] = new Rey(false);
    casillas[7][4] = new Rey(true);
}

Tablero::~Tablero() {
    for (auto& fila : casillas) {
        for (auto& p : fila) delete p;
    }
}

void Tablero::mostrar() {
    for(int i=0;i<8;i++){
        cout << 8-i << " ";
        for(int j=0;j<8;j++){
            if(casillas[i][j]) cout << casillas[i][j]->simbolo << " ";
            else cout << ". ";
        }
        cout << endl;
    }
    cout << "  a b c d e f g h\n";
}

Pieza* Tablero::getPieza(const string& pos) {
    int x = '8'-pos[1];
    int y = pos[0]-'a';
    if(x<0||x>7||y<0||y>7) return nullptr;
    return casillas[x][y];
}

bool Tablero::mover(const string& desde, const string& hasta) {
    int desdeX = '8'-desde[1];
    int desdeY = desde[0]-'a';
    int hastaX = '8'-hasta[1];
    int hastaY = hasta[0]-'a';

    Pieza* p = casillas[desdeX][desdeY];
    if(!p) return false;
    if(!p->movimientoValido(desdeX, desdeY, hastaX, hastaY)) return false;

    delete casillas[hastaX][hastaY]; // Captura
    casillas[hastaX][hastaY] = p;
    casillas[desdeX][desdeY] = nullptr;
    return true;
}

pair<int,int> Tablero::encontrarRey(bool esBlanco) {
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            if(casillas[i][j] && casillas[i][j]->simbolo == (esBlanco ? 'K' : 'k'))
                return {i,j};
    return {-1,-1};
}

bool Tablero::estaEnJaque(bool esBlanco) {
    auto [reyX, reyY] = encontrarRey(esBlanco);
    if(reyX==-1) return true;
    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++){
            Pieza* p = casillas[i][j];
            if(p && p->esBlanca != esBlanco){
                if(p->movimientoValido(i,j,reyX,reyY)) return true;
            }
        }
    return false;
}

bool Tablero::tieneMovimientoLegal(bool esBlanco){
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            Pieza* p = casillas[i][j];
            if(p && p->esBlanca == esBlanco){
                for(int x=0;x<8;x++){
                    for(int y=0;y<8;y++){
                        Tablero copia = *this;
                        string desde = {static_cast<char>('a'+j), static_cast<char>('8'-i)};
                        string hasta = {static_cast<char>('a'+y), static_cast<char>('8'-x)};
                        if(copia.mover(desde,hasta) && !copia.estaEnJaque(esBlanco))
                            return true;
                    }
                }
            }
        }
    }
    return false;
}
