# Ayudantía 9: extender el árbol B de las diapositivas

## Abrir en CLion

```bash
git clone https://github.com/A-benites/ayudantia-arbol-b.git
```
Abre la carpeta con **Open**, carga CMake y ejecuta `ayudantia_arbol_b`. C++17, sin dependencias externas. El menú permite insertar, buscar y recorrer desde el primer momento. Las extensiones pendientes muestran un mensaje explícito y regresan al menú.

## La base que recibes

Se adaptan las clases y los algoritmos de las páginas 11 a 20 de **Ayudantía 9**: `NodoArbolB`, `ArbolB`, `buscar`, `recorrer`, `insertarNoLleno`, `dividirHijo` e `insertar`. Se conservan sus nombres y el flujo de inserción recursiva, dividiendo antes de descender.

| Archivo | Responsabilidad |
| --- | --- |
| `src/ArregloDinamico.h` | Arreglo propio: buffer, capacidad, tamaño, desplazamientos y liberación. |
| `src/Nodo.h` y `src/Nodo.cpp` | Nodo y operaciones recursivas de las diapositivas. |
| `src/ArbolB.h` y `src/ArbolB.cpp` | Raíz, inserción y acceso al árbol. |
| `src/Extensiones.cpp` | Punto de partida de las funciones que integrarás. |
| `src/main.cpp` | Datos de ejemplo y menú para experimentar. |

Se reemplaza `std::vector` por `ArregloDinamico<T>`, implementado aquí con `new[]` y `delete[]`. Su API parecida facilita leer las diapositivas: `reserve` cambia la capacidad, `resize` cambia el tamaño, `insert` desplaza elementos. Los índices se validan. El arreglo libera el buffer; `NodoArbolB` destruye recursivamente sus hijos. Las copias se deshabilitan para evitar liberar dos veces los mismos nodos.

### Ajustes respecto del PDF original

- Se guarda la mediana **antes** de reducir las claves del hijo: consultar `claves[t-1]` después de `resize(t-1)` accede fuera del tamaño lógico.
- Esta división preventiva se usa con **orden par M >= 4**. El taller trabaja con **M = 4**, máximo 3 claves y 4 hijos. Para orden impar hay que cambiar la estrategia de división.
- Se ignoran duplicados: insertar dos veces 12 conserva una sola clave 12.
- `recorrer()` sigue disponible; también acepta un flujo de salida para comparar recorridos.

## Actividad: construye sobre esta base (40 minutos)

Trabaja en pareja. Pueden pedir código a la IA, pero deben integrarlo en estas clases y explicar sus decisiones. No se permite reemplazar el árbol por otra implementación.

**Regla de Estructura de Datos:** sin `vector`, `stack`, `queue`, `list`, `set`, `map`, algoritmos de biblioteca ni punteros inteligentes. Los arreglos, pilas o colas que necesiten se implementan con memoria dinámica y punteros propios. Los flujos de entrada/salida y las excepciones sí se permiten. El arreglo dinámico propio se entrega implementado para mantener breve la sesión.

### 0-7 min: reconocer y ejecutar la base

Ejecuta el programa. Predice el recorrido antes de verlo. Sigue `insertar(6)` después de insertar 10, 20 y 5: la raíz llena se divide **antes** de insertar 6. Se promueve 10 y el resultado es raíz [10], hijos [5,6] y [20]. Localiza la línea que guarda esa mediana y explica por qué debe aparecer antes de `resize`.

### 7-17 min: búsqueda iterativa (obligatoria)

Implementa `ArbolB::buscarIterativo(int clave)` en `Extensiones.cpp`. Debe devolver el mismo nodo que `buscar(clave)`, o `nullptr`. No puede llamarse a sí misma ni delegar en `buscar`.

Comprueba una clave de la raíz (10), claves de distintos hijos (5 y 30), una ausente dentro de un intervalo (13), una mayor que todas (99) y un árbol vacío. Explica cuándo el índice puede ser igual a `claves.size()` y por qué sigue existiendo un hijo válido en un nodo interno.

### 17-25 min: contar todas las claves (obligatoria)

Implementa `contarClaves()` con un auxiliar recursivo. Suma claves de nodos internos y hojas. El auxiliar puede recibir `NodoArbolB*` y retornar 0 para `nullptr`.

El árbol inicial tiene 8 claves. Insertar 12 otra vez conserva 8; insertar 13 produce 9. Un árbol vacío tiene 0. Explica por qué contar solo las hojas da un resultado incorrecto.

### 25-35 min: recorrido iterativo en orden (ampliación)

Implementa `recorrerIterativo(std::ostream& salida)` para producir **exactamente la misma secuencia** que `recorrer(salida)`. No basta un recorrido por niveles. Construye tu propia `Pila` con operaciones `apilar`, `desapilar`, `cima` y `vacia`. Puedes reutilizar el arreglo propio, pero no `std::stack`.

Una pista: cada marco guarda `{NodoArbolB* nodo, int indice}` para recordar el siguiente hijo o clave. Un árbol B puede tener varios hijos; una pila que solo recuerda nodos pierde parte del estado de la llamada recursiva. La pila no es dueña de los nodos del árbol.

Si el tiempo no alcanza, deja el diseño de la pila y la traza de dos pasos; las dos funciones obligatorias deben quedar integradas.

### 35-40 min: demostrar y explicar

Muestra una operación que funciona, un error real de integración y su arreglo. Entrega los archivos cambiados y una nota breve: qué pediste a la IA, qué adaptaste y con qué entradas comprobaste el resultado. Cambien de rol entre los dos retos obligatorios.

## Contrato para la IA

Puedes pegar este mensaje junto con los archivos relevantes:

> Estoy extendiendo este árbol B en C++17. Conserva NodoArbolB, ArbolB, sus firmas y el orden M=4. Uso ArregloDinamico propio y punteros. No uses contenedores, algoritmos de biblioteca ni punteros inteligentes. Implementemos solo [función]. Primero identifica el estado que necesitas conservar; luego indica el archivo y los cambios concretos. Explica cómo trata el árbol vacío y cómo evita índices inválidos.

Cuando falle: pega el error exacto y el código que lo produjo; solicita un cambio localizado. Verifica que la respuesta respete las restricciones antes de incorporarla.

## Casos de referencia

Inserta `10,20,5,6,12,30,7,17` en un árbol nuevo. Inorden esperado:

```text
5 6 7 10 12 17 20 30
```

Repite en un árbol nuevo con entrada ascendente `1..20` y descendente `20..1`: ambos recorridos deben ser `1..20`. Estos casos fuerzan divisiones de hijos y nuevos niveles. En un árbol vacío, los recorridos no imprimen claves.

La eliminación y la inserción completamente iterativa pueden ser actividades posteriores. El objetivo de esta sesión es integrar dos extensiones y comprender la estructura que ya las sostiene.
