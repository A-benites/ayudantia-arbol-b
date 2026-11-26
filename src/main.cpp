#include "ArbolB.h"
#include <iostream>
#include <stdexcept>

int main() {
    ArbolB arbol(4);
    const int datos[] = {10, 20, 5, 6, 12, 30, 7, 17};
    for (int clave : datos) arbol.insertar(clave);
    std::cout << "Insertados: 10 20 5 6 12 30 7 17\nRecorrido base: ";
    arbol.recorrer();
    std::cout << "\nEsperado:       5 6 7 10 12 17 20 30\n";
    for (;;) {
        std::cout << "\n1 Insertar | 2 Buscar recursivo | 3 Buscar iterativo\n"
                  << "4 Contar claves | 5 Recorrer recursivo | 6 Recorrer iterativo | 0 Salir\n> ";
        int opcion;
        if (!(std::cin >> opcion) || opcion == 0) break;
        try {
            int clave = 0;
            if (opcion >= 1 && opcion <= 3) {
                std::cout << "Clave: ";
                if (!(std::cin >> clave)) break;
            }
            switch (opcion) {
            case 1: arbol.insertar(clave); break;
            case 2: std::cout << (arbol.buscar(clave) ? "Encontrada" : "Ausente"); break;
            case 3: std::cout << (arbol.buscarIterativo(clave) ? "Encontrada" : "Ausente"); break;
            case 4: { int total = arbol.contarClaves(); std::cout << "Cantidad: " << total; break; }
            case 5: arbol.recorrer(); break;
            case 6: arbol.recorrerIterativo(std::cout); break;
            default: std::cout << "Opcion invalida";
            }
        } catch (const std::exception& error) {
            std::cout << error.what();
        }
        std::cout << '\n';
    }
}
