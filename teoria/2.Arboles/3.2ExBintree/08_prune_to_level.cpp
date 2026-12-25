/*
Ejercicio 8. Podar por nivel
Fuente: 4.ej-bintree.pdf, página 20.

Eliminar los nodos de A que estén por debajo del nivel indicado.
Sustituir la etiqueta de cada nodo del nivel indicado por la suma de
las etiquetas de su subárbol original, incluida la del propio nodo.
*/

#include <iostream>
#include "fic-bintree/bintree.h"

void prune_to_level(bintree<int>& A, int level);

int main() {
    bintree<int> arbol(10);
    arbol.insert_left(arbol.root(), 7);
    arbol.insert_right(arbol.root(), 15);
    arbol.insert_left(arbol.root().left(), 6);
    arbol.insert_right(arbol.root().left(), 9);
    arbol.insert_left(arbol.root().right(), 12);
    arbol.insert_right(arbol.root().right(), 42);

    prune_to_level(arbol, 1);

    // Salida esperada: Árbol podado por niveles: 10 22 69
    std::cout << "Árbol podado por niveles:";
    for (auto nodo = arbol.begin_level(); nodo != arbol.end_level(); ++nodo) {
        std::cout << ' ' << *nodo;
    }
    std::cout << '\n';

    bintree<int> esperado(10);
    esperado.insert_left(esperado.root(), 22);
    esperado.insert_right(esperado.root(), 69);
    return arbol == esperado ? 0 : 1;
}
