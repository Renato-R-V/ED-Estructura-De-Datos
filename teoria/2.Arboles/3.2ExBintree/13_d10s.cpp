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

using node = bintree<int>::node;

std::list<int> d10s(bintree<int>& T){
    node actual = T.root();
    std::list<int> result;
    bintree<int> aux1, aux2;

    aux1.assign_subtree(T, T.root().right());
    aux2.assign_subtree(T, T.root().left());
    
    if(!T.root().right().null()) {
        auto subcamino = d10s(aux1);
        result.splice(result.end(), subcamino);
    }
    if(!T.root().left().null()) {
        auto subcamino = d10s(aux2);
        result.splice(result.end(), subcamino);
    }

    if(result.back()==10){
        result.push_front(*T.root());
    }
    if(*T.root()==10){
        result.push_front(*T.root());
    }
    return result;
};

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
