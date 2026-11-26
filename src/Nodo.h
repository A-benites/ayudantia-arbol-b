#pragma once
#include "ArregloDinamico.h"
#include <iosfwd>

class NodoArbolB {
public:
    ArregloDinamico<int> claves;
    ArregloDinamico<NodoArbolB*> hijos;
    bool esHoja;
    int M;
    NodoArbolB(int M, bool esHoja);
    ~NodoArbolB();
    NodoArbolB(const NodoArbolB&) = delete;
    NodoArbolB& operator=(const NodoArbolB&) = delete;
    void insertarNoLleno(int nuevaClave);
    void dividirHijo(int indiceHijoLleno, NodoArbolB* hijoLleno);
    NodoArbolB* buscar(int claveBuscada);
    void recorrer(std::ostream& salida);
};
