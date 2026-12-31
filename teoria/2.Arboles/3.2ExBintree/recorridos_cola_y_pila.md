# Recorridos de árboles binarios con cola y pila

Los ejemplos usan [`bintree.h`](fic-bintree/bintree.h), que incluye `bintree.hxx`. Las funciones de recorrido reciben el árbol por referencia constante. Para ejecutar la demostración, copia los bloques C++ en orden a un mismo archivo en esta carpeta y compílalo con `g++ -std=c++20 recorridos.cpp -o recorridos`.

## Qué versión elegir

| Si necesitas… | Usa… |
| --- | --- |
| Todas las etiquetas en orden de anchura | Una cola de nodos |
| Imprimir una línea por nivel | Una cola con el tamaño inicial del nivel o dos colas con `swap` |
| Filtrar etiquetas entre dos niveles | Una cola o una pila de pares `(nodo, nivel)`, según el orden de salida |
| Mantener la idea del ejercicio 7 | Dos pilas con `swap` y un vector para el resultado |
| Guardar los niveles para usarlos después | Una cola y un vector de vectores |
| Encontrar el nivel más cercano con una etiqueta | Una cola de pares y parada en la primera coincidencia |
| Visitar en profundidad | Una pila en preorden, inorden o postorden |

## Cabecera común

```cpp
#include <cstddef>
#include <iostream>
#include <optional>
#include <queue>
#include <stack>
#include <utility>
#include <vector>
#include "fic-bintree/bintree.h"

template <typename T>
using Nodo = typename bintree<T>::node;
```

## Cola · recorrido por niveles

### Una cola para recorrer en anchura

Solo hace falta guardar los nodos pendientes. `front()` lee el primero y `pop()` lo retira. Encola el hijo izquierdo antes que el derecho para conservar ese orden dentro del nivel.

```cpp
template <typename T>
std::vector<T> recorrido_en_anchura(const bintree<T>& arbol) {
    std::vector<T> etiquetas;
    if (arbol.empty()) return etiquetas;

    std::queue<Nodo<T>> cola;
    cola.push(arbol.root());

    while (!cola.empty()) {
        auto nodo = cola.front();
        cola.pop();
        etiquetas.push_back(*nodo);

        if (auto izq = nodo.left(); !izq.null()) cola.push(izq);
        if (auto der = nodo.right(); !der.null()) cola.push(der);
    }
    return etiquetas;
}
```

### Una línea por nivel con una cola

Guarda `cola.size()` justo al empezar cada nivel. Ese valor es el número de nodos que vas a imprimir en la línea. Los hijos que añadas se procesarán en la siguiente vuelta del `while`.

```cpp
template <typename T>
void imprimir_por_niveles(const bintree<T>& arbol, std::ostream& salida) {
    if (arbol.empty()) return;

    std::queue<Nodo<T>> cola;
    cola.push(arbol.root());

    while (!cola.empty()) {
        const auto nodos_del_nivel = cola.size();
        for (std::size_t i = 0; i < nodos_del_nivel; ++i) {
            auto nodo = cola.front();
            cola.pop();

            if (i > 0) salida << ' ';
            salida << *nodo;

            if (auto izq = nodo.left(); !izq.null()) cola.push(izq);
            if (auto der = nodo.right(); !der.null()) cola.push(der);
        }
        salida << '\n';
    }
}
```

El `for (auto pendientes = cola.size(); pendientes > 0; --pendientes)` también captura el tamaño una sola vez. Aquí el índice `i` sirve además para decidir cuándo separar las etiquetas con un espacio.

### Una línea por nivel con dos colas y `swap`

`actual` contiene el nivel que estás imprimiendo. `siguiente` recibe sus hijos. Al vaciar `actual`, puedes imprimir el salto de línea y pasar al siguiente nivel con `swap`. Esta forma deja visible el cambio de nivel en la estructura del bucle.

```cpp
template <typename T>
void imprimir_niveles_con_swap(const bintree<T>& arbol, std::ostream& salida) {
    if (arbol.empty()) return;

    std::queue<Nodo<T>> actual, siguiente;
    actual.push(arbol.root());

    while (!actual.empty()) {
        bool primera_etiqueta = true;
        while (!actual.empty()) {
            auto nodo = actual.front();
            actual.pop();

            if (!primera_etiqueta) salida << ' ';
            salida << *nodo;
            primera_etiqueta = false;

            if (auto izq = nodo.left(); !izq.null()) siguiente.push(izq);
            if (auto der = nodo.right(); !der.null()) siguiente.push(der);
        }
        salida << '\n';
        actual.swap(siguiente);
    }
}
```

### Filtrar por nivel con una cola de pares

Cada entrada lleva el nodo y su profundidad. La raíz tiene nivel `0`. Se incluyen los dos extremos y se dejan de encolar hijos al llegar a `hasta`. Para pedir un solo nivel, pasa el mismo valor en `desde` y `hasta`. Si `desde < 0` o `desde > hasta`, obtienes un vector vacío.

```cpp
template <typename T>
std::vector<T> etiquetas_niveles_cola(const bintree<T>& arbol, int desde, int hasta) {
    std::vector<T> etiquetas;
    if (arbol.empty() || desde < 0 || desde > hasta) return etiquetas;

    std::queue<std::pair<Nodo<T>, int>> cola;
    cola.emplace(arbol.root(), 0);

    while (!cola.empty()) {
        auto [nodo, nivel] = cola.front();
        cola.pop();

        if (nivel >= desde) etiquetas.push_back(*nodo);
        if (nivel == hasta) continue;

        if (auto izq = nodo.left(); !izq.null()) cola.emplace(izq, nivel + 1);
        if (auto der = nodo.right(); !der.null()) cola.emplace(der, nivel + 1);
    }
    return etiquetas;
}
```

### Variante adicional · guardar los niveles como grupos

Devuelve un vector por nivel. Quien llama puede imprimirlos, probarlos o usar solo el grupo que le interese. El tamaño inicial de la cola indica cuántas etiquetas pertenecen al grupo actual.

```cpp
template <typename T>
std::vector<std::vector<T>> agrupar_por_niveles(const bintree<T>& arbol) {
    std::vector<std::vector<T>> niveles;
    if (arbol.empty()) return niveles;

    std::queue<Nodo<T>> cola;
    cola.push(arbol.root());

    while (!cola.empty()) {
        const auto cantidad = cola.size();
        auto& etiquetas_del_nivel = niveles.emplace_back();
        etiquetas_del_nivel.reserve(cantidad);

        for (std::size_t i = 0; i < cantidad; ++i) {
            auto nodo = cola.front();
            cola.pop();
            etiquetas_del_nivel.push_back(*nodo);

            if (auto izq = nodo.left(); !izq.null()) cola.push(izq);
            if (auto der = nodo.right(); !der.null()) cola.push(der);
        }
    }
    return niveles;
}
```

### Variante adicional · buscar la coincidencia más cercana a la raíz

Si una etiqueta aparece a varias profundidades, el orden de la cola permite devolver el nivel de la primera coincidencia en cuanto aparece. `std::nullopt` representa la ausencia y deja `0` como resultado válido para la raíz.

```cpp
template <typename T>
std::optional<std::size_t> nivel_primera_coincidencia(const bintree<T>& arbol,
                                                      const T& etiqueta) {
    if (arbol.empty()) return std::nullopt;

    std::queue<std::pair<Nodo<T>, std::size_t>> cola;
    cola.emplace(arbol.root(), 0);

    while (!cola.empty()) {
        auto [nodo, nivel] = cola.front();
        cola.pop();
        if (*nodo == etiqueta) return nivel;

        if (auto izq = nodo.left(); !izq.null()) cola.emplace(izq, nivel + 1);
        if (auto der = nodo.right(); !der.null()) cola.emplace(der, nivel + 1);
    }
    return std::nullopt;
}
```

## Pila · recorrido en profundidad

### Preorden con una pila

La visita ocurre al sacar el nodo. Apila primero el hijo derecho para procesar antes el izquierdo. El orden es nodo, subárbol izquierdo y subárbol derecho.

```cpp
template <typename T>
std::vector<T> preorden_con_pila(const bintree<T>& arbol) {
    std::vector<T> etiquetas;
    if (arbol.empty()) return etiquetas;

    std::stack<Nodo<T>> pila;
    pila.push(arbol.root());

    while (!pila.empty()) {
        auto nodo = pila.top();
        pila.pop();
        etiquetas.push_back(*nodo);

        if (auto der = nodo.right(); !der.null()) pila.push(der);
        if (auto izq = nodo.left(); !izq.null()) pila.push(izq);
    }
    return etiquetas;
}
```

### Filtrar por profundidad con una pila de pares

Si el ejercicio admite cualquier orden, como el ejercicio 7, esta versión recoge las etiquetas en preorden. Cada nodo lleva su profundidad y las ramas se dejan de seguir al llegar al límite superior.

```cpp
template <typename T>
std::vector<T> etiquetas_niveles_pila(const bintree<T>& arbol, int desde, int hasta) {
    std::vector<T> etiquetas;
    if (arbol.empty() || desde < 0 || desde > hasta) return etiquetas;

    std::stack<std::pair<Nodo<T>, int>> pila;
    pila.emplace(arbol.root(), 0);

    while (!pila.empty()) {
        auto [nodo, nivel] = pila.top();
        pila.pop();

        if (nivel >= desde) etiquetas.push_back(*nodo);
        if (nivel == hasta) continue;

        if (auto der = nodo.right(); !der.null()) pila.emplace(der, nivel + 1);
        if (auto izq = nodo.left(); !izq.null()) pila.emplace(izq, nivel + 1);
    }
    return etiquetas;
}
```

### Variante adicional · inorden con una pila

Baja todo lo posible a la izquierda y guarda los nodos en la pila. Cuando ya no puedas bajar, recupera el último nodo, recógelo y continúa por su subárbol derecho. En un árbol binario de búsqueda, este recorrido da las etiquetas ordenadas.

```cpp
template <typename T>
std::vector<T> inorden_con_pila(const bintree<T>& arbol) {
    std::vector<T> etiquetas;
    std::stack<Nodo<T>> pila;
    auto nodo = arbol.root();

    while (!nodo.null() || !pila.empty()) {
        while (!nodo.null()) {
            pila.push(nodo);
            nodo = nodo.left();
        }

        nodo = pila.top();
        pila.pop();
        etiquetas.push_back(*nodo);
        nodo = nodo.right();
    }
    return etiquetas;
}
```

### Variante adicional · postorden con una pila

El nodo se visita después de sus hijos. Cada entrada de la pila indica si toca recorrer sus hijos o recoger su etiqueta. Al guardar primero la visita pendiente del padre, queda debajo de las visitas de ambos hijos.

```cpp
template <typename T>
std::vector<T> postorden_con_pila(const bintree<T>& arbol) {
    std::vector<T> etiquetas;
    if (arbol.empty()) return etiquetas;

    struct Paso {
        Nodo<T> nodo;
        bool recoger_etiqueta;
    };

    std::stack<Paso> pila;
    pila.push({arbol.root(), false});

    while (!pila.empty()) {
        auto [nodo, recoger_etiqueta] = pila.top();
        pila.pop();

        if (recoger_etiqueta) {
            etiquetas.push_back(*nodo);
            continue;
        }

        pila.push({nodo, true});
        if (auto der = nodo.right(); !der.null()) pila.push({der, false});
        if (auto izq = nodo.left(); !izq.null()) pila.push({izq, false});
    }
    return etiquetas;
}
```

## Tu variante del ejercicio 7 · dos pilas con `swap`

Aunque usa pilas, esta variante visita niveles completos. Cada pila representa un nivel y `swap` marca la transición. Es adecuada si el orden dentro de cada nivel es libre. Se guarda cada etiqueta directamente en el vector y se omiten los hijos del último nivel pedido. [Ejercicio 7](07_etiquetas_entre_niveles.cpp)

```cpp
template <typename T>
std::vector<T> etiquetas_niveles_dos_pilas(const bintree<T>& arbol, int desde, int hasta) {
    std::vector<T> etiquetas;
    if (arbol.empty() || desde < 0 || desde > hasta) return etiquetas;

    std::stack<Nodo<T>> actual, siguiente;
    actual.push(arbol.root());

    for (int nivel = 0; !actual.empty(); ++nivel) {
        while (!actual.empty()) {
            auto nodo = actual.top();
            actual.pop();
            if (nivel >= desde) etiquetas.push_back(*nodo);
            if (nivel == hasta) continue;

            if (auto izq = nodo.left(); !izq.null()) siguiente.push(izq);
            if (auto der = nodo.right(); !der.null()) siguiente.push(der);
        }

        if (nivel == hasta) break;
        actual.swap(siguiente);
    }
    return etiquetas;
}
```

## Un ejemplo común

```text
    A
   / \
  B   C
 /
D
```

```cpp
void imprimir_linea(const std::vector<char>& etiquetas) {
    for (std::size_t i = 0; i < etiquetas.size(); ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << etiquetas[i];
    }
    std::cout << '\n';
}

int main() {
    bintree<char> arbol('A');
    arbol.insert_left(arbol.root(), 'B');
    arbol.insert_right(arbol.root(), 'C');
    arbol.insert_left(arbol.root().left(), 'D');

    imprimir_por_niveles(arbol, std::cout);
    imprimir_linea(preorden_con_pila(arbol));
    imprimir_linea(inorden_con_pila(arbol));
    imprimir_linea(postorden_con_pila(arbol));
}
```

```text
A
B C
D
A B D C
D B A C
D B C A
```

En ese mismo árbol, filtrar los niveles `[1, 2]` produce `B C D` con la cola, `B D C` en profundidad y `C B D` con dos pilas. Las tres respuestas contienen las mismas etiquetas. La búsqueda de `D` devuelve el nivel `2`. Agrupar por niveles devuelve `{{'A'}, {'B', 'C'}, {'D'}}`.

### Casos límite

| Caso | Resultado esperado |
| --- | --- |
| Árbol vacío | Los recorridos devuelven un vector vacío o dejan el flujo intacto. La búsqueda devuelve `std::nullopt`. |
| Solo la raíz | Se visita una vez. Su nivel es `0`. |
| Nodo con un único hijo derecho | Sigue contando como el siguiente nivel. |
| Intervalo `[2, 2]` en el ejemplo | Se recoge únicamente `D`. |
| Intervalo `[3, 5]` en el ejemplo | Se obtiene un vector vacío. |
| Etiquetas repetidas | Los recorridos conservan cada aparición. La búsqueda devuelve la profundidad mínima. |

## Criterios de diseño

- Usa `front()` con la cola y `top()` con la pila. Guarda el nodo antes de `pop()`, que retira la entrada.
- Si solo vas a imprimir, escribe en el flujo durante el recorrido. Si el resultado se va a reutilizar, devuélvelo como vector.
- El recorrido completo visita `n` nodos en `O(n)`. El espacio de trabajo es `O(w)` para las variantes por niveles, donde `w` es la anchura máxima, y `O(h)` para las variantes en profundidad con pila, donde `h` es la altura medida en nodos. Cuenta aparte el espacio del resultado que devuelvas.
