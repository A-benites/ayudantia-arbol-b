#include "ArbolB.h"
#include <iostream>
#include <stdexcept>

ArbolB::ArbolB(int M) : M(M) {
    // La division antes de descender requiere M par; usamos M = 4.
    if (M < 4 || M % 2 != 0)
        throw std::invalid_argument("Use un orden par >= 4 (en clase, 4)");
}
ArbolB::~ArbolB() { delete raiz; }
void ArbolB::recorrer() { recorrer(std::cout); }
void ArbolB::recorrer(std::ostream& salida) {
    if (raiz != nullptr) raiz->recorrer(salida);
}
NodoArbolB* ArbolB::buscar(int clave) {
    return raiz == nullptr ? nullptr : raiz->buscar(clave);
}
void ArbolB::insertar(int clave) {
    // Claves unicas: insertar un duplicado no modifica el arbol.
    if (buscar(clave) != nullptr) return;
    if (raiz == nullptr) {
        raiz = new NodoArbolB(M, true);
        raiz->claves.push_back(clave);
    } else if (raiz->claves.size() == M - 1) {
        NodoArbolB* nuevaRaiz = new NodoArbolB(M, false);
        nuevaRaiz->hijos.push_back(raiz);
        nuevaRaiz->dividirHijo(0, raiz);
        int indiceHijo = nuevaRaiz->claves[0] < clave ? 1 : 0;
        nuevaRaiz->hijos[indiceHijo]->insertarNoLleno(clave);
        raiz = nuevaRaiz;
    } else {
        raiz->insertarNoLleno(clave);
    }
}
