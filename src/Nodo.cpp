#include "Nodo.h"
#include <ostream>

NodoArbolB::NodoArbolB(int M, bool esHoja) : esHoja(esHoja), M(M) {
    claves.reserve(M - 1);
    hijos.reserve(M);
}
NodoArbolB::~NodoArbolB() {
    for (int i = 0; i < hijos.size(); ++i) delete hijos[i];
}
void NodoArbolB::recorrer(std::ostream& salida) {
    int indiceClave;
    for (indiceClave = 0; indiceClave < claves.size(); ++indiceClave) {
        if (!esHoja) hijos[indiceClave]->recorrer(salida);
        salida << claves[indiceClave] << ' ';
    }
    if (!esHoja) hijos[indiceClave]->recorrer(salida);
}
NodoArbolB* NodoArbolB::buscar(int claveBuscada) {
    int indiceBusqueda = 0;
    while (indiceBusqueda < claves.size() && claveBuscada > claves[indiceBusqueda])
        ++indiceBusqueda;
    if (indiceBusqueda < claves.size() && claves[indiceBusqueda] == claveBuscada)
        return this;
    if (esHoja) return nullptr;
    return hijos[indiceBusqueda]->buscar(claveBuscada);
}
void NodoArbolB::insertarNoLleno(int nuevaClave) {
    int indiceInsercion = claves.size() - 1;
    if (esHoja) {
        claves.push_back(0);
        while (indiceInsercion >= 0 && claves[indiceInsercion] > nuevaClave) {
            claves[indiceInsercion + 1] = claves[indiceInsercion];
            --indiceInsercion;
        }
        claves[indiceInsercion + 1] = nuevaClave;
    } else {
        while (indiceInsercion >= 0 && claves[indiceInsercion] > nuevaClave)
            --indiceInsercion;
        int indiceHijo = indiceInsercion + 1;
        if (hijos[indiceHijo]->claves.size() == M - 1) {
            dividirHijo(indiceHijo, hijos[indiceHijo]);
            if (claves[indiceHijo] < nuevaClave) ++indiceHijo;
        }
        hijos[indiceHijo]->insertarNoLleno(nuevaClave);
    }
}
void NodoArbolB::dividirHijo(int indiceHijoLleno, NodoArbolB* hijoLleno) {
    const int t = M / 2;
    // Guardar antes de resize: el codigo de la diapositiva la consulta despues.
    const int mediana = hijoLleno->claves[t - 1];
    NodoArbolB* nuevoHijo = new NodoArbolB(M, hijoLleno->esHoja);
    for (int j = 0; j < t - 1; ++j)
        nuevoHijo->claves.push_back(hijoLleno->claves[j + t]);
    if (!hijoLleno->esHoja) {
        for (int j = 0; j < t; ++j)
            nuevoHijo->hijos.push_back(hijoLleno->hijos[j + t]);
        // Los hijos de la derecha pasan a ser propiedad de nuevoHijo.
        hijoLleno->hijos.resize(t);
    }
    hijoLleno->claves.resize(t - 1);
    hijos.insert(indiceHijoLleno + 1, nuevoHijo);
    claves.insert(indiceHijoLleno, mediana);
}
