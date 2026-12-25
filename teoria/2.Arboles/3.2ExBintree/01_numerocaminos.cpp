/*
Ejercicio 1. Caminos que suman k
Fuente: 4.ej-bintree.pdf, página 2.

Dado un árbol binario de enteros, contar los caminos que empiezan en
el nodo n y terminan en una hoja y cuyas etiquetas suman exactamente k.
En la suma se incluyen tanto n como la hoja final.

En el ejemplo del PDF, desde n = 5 y para k = 15 hay dos caminos:
5 → 4 → 6 y 5 → 8 → 2.
*/

#include <iostream>
#include "fic-bintree/bintree.h"


int numerocaminos(int k, bintree<int>::node n)



int main() {
    bintree<int> arbol(5);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 4);
    arbol.insert_right(raiz, 8);
    arbol.insert_left(raiz.left(), 6);
    arbol.insert_right(raiz.left(), 7);
    arbol.insert_left(raiz.right(), 4);
    arbol.insert_right(raiz.right(), 2);

    // Salida esperada al ejecutar: 2
    // Los caminos son 5 → 4 → 6 y 5 → 8 → 2.
    const int resultado = numerocaminos(15, raiz);
    std::cout << resultado << '\n';
    return resultado == 2 ? 0 : 1;
}
