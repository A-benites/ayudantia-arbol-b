#include "BTree.h"

#include <iostream>
#include <string>
#include <vector>

void show_result(const std::string& name, bool actual, bool expected) {
    std::cout << (actual == expected ? "[OK] " : "[REVISAR] ") << name
              << " | esperado: " << (expected ? "true" : "false")
              << " | actual: " << (actual ? "true" : "false") << '\n';
}

void show_result(const std::string& name,
                 const std::vector<int>& actual,
                 const std::vector<int>& expected) {
    std::cout << (actual == expected ? "[OK] " : "[REVISAR] ") << name << "\n"
              << "  esperado: ";
    for (int key : expected) {
        std::cout << key << ' ';
    }
    std::cout << "\n  actual:   ";
    for (int key : actual) {
        std::cout << key << ' ';
    }
    std::cout << '\n';
}

int main() {
    BTree tree = BTree::demo_tree();

    show_result("Búsqueda recursiva de 12", tree.contains_recursive(12), true);
    show_result("Búsqueda iterativa de 12", tree.contains_iterative(12), true);
    show_result("Búsqueda iterativa de 99", tree.contains_iterative(99), false);

    show_result("Recorrido recursivo en orden",
                 tree.inorder_recursive(),
                 {5, 6, 10, 12, 15, 20, 25, 30});
    show_result("Recorrido iterativo por niveles",
                 tree.level_order_iterative(),
                 {10, 20, 5, 6, 12, 15, 25, 30});

    BTree inserted;
    for (int key : {10, 20, 5, 6}) {
        inserted.insert(key);
    }
    show_result("Inserción y claves ordenadas",
                 inserted.inorder_recursive(),
                 {5, 6, 10, 20});
    show_result("Clave promovida a la raíz", inserted.root_keys(), {10});
    std::cout << (inserted.height() == 2 ? "[OK] " : "[REVISAR] ")
              << "La raíz se divide y el árbol alcanza altura 2"
              << " | altura actual: " << inserted.height() << '\n';

    return 0;
}
