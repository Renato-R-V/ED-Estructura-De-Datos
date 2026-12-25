/*
Ejercicio 13. Camino hasta la etiqueta 10
Fuente: 4.ej-bintree.pdf, página 34.

Devolver en una lista las etiquetas del camino desde la raíz de T
hasta el nodo etiquetado con 10. Se garantiza que existe exactamente
un nodo con la etiqueta 10.
*/

#include <iostream>
#include <list>
#include "fic-bintree/bintree.h"

std::list<int> d10s(bintree<int>& T);

int main() {
    bintree<int> arbol(3);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 7);
    arbol.insert_right(raiz, 9);
    arbol.insert_right(raiz.right(), 15);
    auto nodo15 = raiz.right().right();
    arbol.insert_left(nodo15, 17);
    arbol.insert_right(nodo15, 19);
    arbol.insert_right(nodo15.left(), 10);

    const std::list<int> esperado{3, 9, 15, 17, 10};
    const std::list<int> resultado = d10s(arbol);

    // Salida esperada al ejecutar.
    // Camino hasta 10: 3 9 15 17 10
    std::cout << "Camino hasta 10:";
    for (int etiqueta : resultado) {
        std::cout << ' ' << etiqueta;
    }
    std::cout << '\n';
    return resultado == esperado ? 0 : 1;
}
