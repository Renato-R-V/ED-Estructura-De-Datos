/*
Ejercicio 11. Camino ascendente
Fuente: 4.ej-bintree.pdf, página 28.

Devolver true si existe un camino de n a una hoja de A con etiquetas
en orden ascendente y false si no existe. En la solución del PDF,
el orden es no decreciente: dos etiquetas consecutivas pueden coincidir.
*/

#include <iostream>
#include "fic-bintree/bintree.h"

bool camino_ordenado(bintree<int>::node n, bintree<int>& A){
    
};

int main() {
    bintree<int> primero(3);
    auto raiz = primero.root();
    primero.insert_left(raiz, 6);
    primero.insert_right(raiz, 7);
    primero.insert_left(raiz.left(), 1);
    primero.insert_right(raiz.left(), 3);
    primero.insert_left(raiz.right(), 9);
    primero.insert_right(raiz.right(), 5);

    bintree<int> segundo(primero);
    *segundo.root().right() = 9;
    *segundo.root().right().left() = 8;

    const bool resultadoPrimero = camino_ordenado(primero.root(), primero);
    const bool resultadoSegundo = camino_ordenado(segundo.root(), segundo);

    // Salida esperada al ejecutar (el primer árbol tiene el camino 3, 7, 9).
    // Primer árbol: true
    // Segundo árbol: false
    std::cout << std::boolalpha
              << "Primer árbol: " << resultadoPrimero << '\n'
              << "Segundo árbol: " << resultadoSegundo << '\n';
    return resultadoPrimero && !resultadoSegundo ? 0 : 1;
}
