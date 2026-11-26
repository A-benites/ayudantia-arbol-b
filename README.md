# Ayudantía: árbol B

Proyecto inicial para abrir directamente en CLion. Está hecho en C++17 y usa CMake; no requiere librerías externas.

## Descargar y abrir

```bash
git clone https://github.com/A-benites/ayudantia-arbol-b.git
```

En CLion, selecciona **Open** y abre la carpeta `ayudantia-arbol-b`. Espera a que termine la carga de CMake y ejecuta `ayudantia_arbol_b`.

El proyecto compila aunque queden tareas pendientes. Al ejecutar, el programa compara los resultados esperados con los resultados actuales para mostrar dónde empezar.

## Reglas de esta implementación

- Orden `M = 4`.
- Máximo de 4 hijos y 3 claves por nodo.
- Cada nodo no raíz tiene al menos 1 clave.
- Una raíz interna tiene al menos 2 hijos. Una raíz que es hoja puede tener 0 hijos.
- Las claves de los nodos y los subárboles se mantienen ordenados.

## Misiones

1. Implementar la búsqueda iterativa siguiendo el mismo camino que `contains_recursive`.
2. Implementar un recorrido iterativo por niveles con una cola.
3. Implementar `insert` y provocar una división de raíz al insertar `10, 20, 5, 6`.

Las versiones recursivas de búsqueda y recorrido en orden ya están implementadas para servir de referencia. No cambies las firmas de los métodos: el programa principal las usa.

## Uso de IA durante la ayudantía

Primero intenta explicar el error con tu pareja. Luego puedes pedirle a la IA:

- «Explícame este error y qué invariante debería revisar. No escribas código todavía».
- «Sigue la búsqueda de la clave 12 paso a paso en este árbol».
- «Sugiere el cambio mínimo para este TODO y qué resultado debería comprobar».

Antes de aceptar un cambio, explica qué invariante conserva y vuelve a ejecutar el programa.
