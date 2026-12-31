/*
Ejercicio 10. Listar los k-nodos
Fuente: 4.ej-bintree.pdf, página 25.

Devolver la lista de etiquetas de los nodos de A para los que la
diferencia absoluta entre el número de nodos de sus subárboles
izquierdo y derecho es al menos k. Para el árbol del PDF y k = 2,
las etiquetas que cumplen son 10 y 15.
*/

#include <iostream>
#include <list>
#include "fic-bintree/bintree.h"

using Nodo = bintree<int>::node;
using preorden_iterator = bintree<int>::preorder_iterator;

int contar_nodos(Nodo n) {
    if (n.null())
        return 0;

    return 1 + contar_nodos(n.left()) + contar_nodos(n.right());
}

void buscar_knodos(Nodo n, int k, std::list<int>& sol) {
    if (n.null()) return;

    int izquierda = contar_nodos(n.left());
    int derecha = contar_nodos(n.right());

    if (std::abs(izquierda - derecha) >= k)
        sol.push_back(*n); // Aquí *n sí es la etiqueta del nodo

    buscar_knodos(n.left(), k, sol);
    buscar_knodos(n.right(), k, sol);
}


int main() {
    bintree<int> arbol(10);
    arbol.insert_left(arbol.root(), 7);
    arbol.insert_right(arbol.root(), 15);
    arbol.insert_left(arbol.root().left(), 6);
    arbol.insert_right(arbol.root().left(), 9);
    arbol.insert_left(arbol.root().right(), 12);
    arbol.insert_right(arbol.root().right(), 20);

    auto nodo20 = arbol.root().right().right();
    arbol.insert_left(nodo20, 3);
    arbol.insert_right(nodo20, 5);
    arbol.insert_left(nodo20.right(), 8);

    std::list<int> etiquetas = knodos(arbol, 2);

    // Salida esperada del PDF: k-nodos con k = 2: 10 15
    // El enunciado admite cualquier orden para las mismas etiquetas.
    std::cout << "k-nodos con k = 2:";
    for (int etiqueta : etiquetas) {
        std::cout << ' ' << etiqueta;
    }
    std::cout << '\n';

    etiquetas.sort();
    const std::list<int> esperadas{10, 15};
    return etiquetas == esperadas ? 0 : 1;
}
