/*
Ejercicio 9. Isomorfismo de árboles
Fuente: 4.ej-bintree.pdf, página 23.

Determinar si se puede obtener en B2 la estructura de B1 mediante
intercambios de los subárboles izquierdo y derecho de sus nodos.
*/

#include <iostream>
#include "fic-bintree/bintree.h"

bool btisomorph(bintree<int>& B1, bintree<int>& B2);

int main() {
    bintree<int> b1(1);
    b1.insert_right(b1.root(), 2);
    b1.insert_left(b1.root().right(), 3);
    b1.insert_right(b1.root().right(), 4);

    bintree<int> b2(1);
    b2.insert_left(b2.root(), 2);
    b2.insert_left(b2.root().left(), 4);
    b2.insert_right(b2.root().left(), 3);

    bintree<int> b3(1);
    b3.insert_left(b3.root(), 2);
    b3.insert_right(b3.root(), 3);
    b3.insert_left(b3.root().left(), 4);

    const bool isomorfos12 = btisomorph(b1, b2);
    const bool isomorfos13 = btisomorph(b1, b3);

    // Salida esperada al ejecutar:
    // B1 y B2 isomorfos: true
    // B1 y B3 isomorfos: false
    std::cout << std::boolalpha
              << "B1 y B2 isomorfos: " << isomorfos12 << '\n'
              << "B1 y B3 isomorfos: " << isomorfos13 << '\n';

    return isomorfos12 && !isomorfos13 ? 0 : 1;
}
