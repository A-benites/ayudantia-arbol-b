#pragma once
#include "Nodo.h"
#include <iosfwd>

class ArbolB {
    NodoArbolB* raiz = nullptr;
    int M;
public:
    explicit ArbolB(int M);
    ~ArbolB();
    ArbolB(const ArbolB&) = delete;
    ArbolB& operator=(const ArbolB&) = delete;
    void insertar(int clave);
    NodoArbolB* buscar(int clave);
    void recorrer();
    void recorrer(std::ostream& salida);
    NodoArbolB* buscarIterativo(int clave);       // Reto 1
    int contarClaves();                          // Reto 2
    void recorrerIterativo(std::ostream& salida); // Reto 3
};
