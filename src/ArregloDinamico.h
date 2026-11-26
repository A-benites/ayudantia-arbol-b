#pragma once
#include <stdexcept>

// Para int y punteros: libera el buffer, no los objetos apuntados.
template<class T>
class ArregloDinamico {
    T* datos = nullptr;
    int cantidad = 0;
    int capacidad = 0;
public:
    ArregloDinamico() = default;
    ~ArregloDinamico() { delete[] datos; }
    ArregloDinamico(const ArregloDinamico&) = delete;
    ArregloDinamico& operator=(const ArregloDinamico&) = delete;
    int size() const { return cantidad; }
    T& operator[](int i) {
        if (i < 0 || i >= cantidad) throw std::out_of_range("Indice fuera del arreglo");
        return datos[i];
    }
    const T& operator[](int i) const {
        if (i < 0 || i >= cantidad) throw std::out_of_range("Indice fuera del arreglo");
        return datos[i];
    }
    void reserve(int n) {
        if (n <= capacidad) return;
        T* nuevo = new T[n]{};
        for (int i = 0; i < cantidad; ++i) nuevo[i] = datos[i];
        delete[] datos;
        datos = nuevo;
        capacidad = n;
    }
    void push_back(T valor) {
        if (cantidad == capacidad) reserve(capacidad == 0 ? 2 : capacidad * 2);
        datos[cantidad++] = valor;
    }
    void insert(int posicion, T valor) {
        if (posicion < 0 || posicion > cantidad) throw std::out_of_range("Posicion invalida");
        push_back(valor);
        for (int i = cantidad - 1; i > posicion; --i) datos[i] = datos[i - 1];
        datos[posicion] = valor;
    }
    void resize(int n) {
        if (n < 0) throw std::invalid_argument("Tamano negativo");
        reserve(n);
        for (int i = cantidad; i < n; ++i) datos[i] = T{};
        cantidad = n;
    }
};
