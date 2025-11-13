#ifndef PIEZA_H
#define PIEZA_H

class Pieza {
public:
    char simbolo;
    bool esBlanca;

    Pieza(char s, bool color) : simbolo(s), esBlanca(color) {}
    virtual ~Pieza() {}

    virtual bool movimientoValido(int desdeX, int desdeY, int hastaX, int hastaY) = 0;
};

#endif
