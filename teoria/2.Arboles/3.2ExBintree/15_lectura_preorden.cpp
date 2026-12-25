/*
Ejercicio 15. Lectura en preorden con centinelas
Fuente: 4.ej-bintree.pdf, página 40.

Sobrecargar operator>> para leer un árbol binario en preorden. Cada
subárbol vacío se representa con un centinela x o #. Guardar el
resultado en a y devolver el flujo de entrada.

Ejemplo de entrada: A B x x C D x x E x x.
*/

#include <iostream>
#include <sstream>
#include "fic-bintree/bintree.h"

template <class T>
std::istream& operator>>(std::istream& in, bintree<T>& a);

int main() {
    std::istringstream entrada("A B x x C D x x E x x");
    bintree<char> arbol;
    std::istream& flujo = entrada >> arbol;

    bintree<char> esperado('A');
    auto raiz = esperado.root();
    esperado.insert_left(raiz, 'B');
    esperado.insert_right(raiz, 'C');
    esperado.insert_left(raiz.right(), 'D');
    esperado.insert_right(raiz.right(), 'E');

    const bool arbolCorrecto = arbol == esperado;
    const bool flujoCorrecto = &flujo == &entrada;

    // Salida esperada al ejecutar.
    // Árbol esperado (estructura y etiquetas): true
    // Devuelve el flujo de entrada: true
    std::cout << std::boolalpha
              << "Árbol esperado (estructura y etiquetas): " << arbolCorrecto << '\n'
              << "Devuelve el flujo de entrada: " << flujoCorrecto << '\n';
    return arbolCorrecto && flujoCorrecto ? 0 : 1;
}
