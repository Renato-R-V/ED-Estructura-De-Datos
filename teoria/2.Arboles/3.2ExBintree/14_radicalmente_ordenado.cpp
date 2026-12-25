/*
Ejercicio 14. Árbol radicalmente ordenado
Fuente: 4.ej-bintree.pdf, página 37.

Dado un árbol binario homogéneo con etiquetas distintas, devolver
true si cada etiqueta es menor que las de sus hijos y si en cada
nivel todas las etiquetas están en orden creciente de izquierda
a derecha. Devolver false si falla alguna de las condiciones.
*/

#include <iostream>
#include "fic-bintree/bintree.h"

bool radicalmente_ordenado(bintree<int>& A);

int main() {
    bintree<int> primero(2);
    auto raizPrimero = primero.root();
    primero.insert_left(raizPrimero, 3);
    primero.insert_right(raizPrimero, 5);
    primero.insert_left(raizPrimero.left(), 6);
    primero.insert_right(raizPrimero.left(), 7);
    primero.insert_left(raizPrimero.right(), 9);
    primero.insert_right(raizPrimero.right(), 10);

    bintree<int> segundo(5);
    segundo.insert_left(segundo.root(), 2);
    segundo.insert_right(segundo.root(), 8);

    bintree<int> tercero(2);
    auto raizTercero = tercero.root();
    tercero.insert_left(raizTercero, 5);
    tercero.insert_right(raizTercero, 8);
    tercero.insert_left(raizTercero.left(), 9);
    tercero.insert_right(raizTercero.left(), 7);
    tercero.insert_left(raizTercero.right(), 6);
    tercero.insert_right(raizTercero.right(), 10);

    const bool resultadoPrimero = radicalmente_ordenado(primero);
    const bool resultadoSegundo = radicalmente_ordenado(segundo);
    const bool resultadoTercero = radicalmente_ordenado(tercero);

    // Salida esperada al ejecutar.
    // Primer árbol: true
    // Segundo árbol: false
    // Tercer árbol: false
    std::cout << std::boolalpha
              << "Primer árbol: " << resultadoPrimero << '\n'
              << "Segundo árbol: " << resultadoSegundo << '\n'
              << "Tercer árbol: " << resultadoTercero << '\n';
    return resultadoPrimero && !resultadoSegundo && !resultadoTercero ? 0 : 1;
}
