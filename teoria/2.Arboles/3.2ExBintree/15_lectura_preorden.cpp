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

using namespace std;

/*
Intento anterior:

std::istream& operator>>(std::istream& in, bintree<char>& a) {
    if (a.root().null()) {
        in >> *a.root();
    }
    if (a.root().left().null() || (in == 'x' || in == '#')) {
        in >> *a.root().left();
    } else {
        in >> *a.root().right();
    }
    return in;
}

No funciona porque root() puede ser nulo al desreferenciarlo, no se puede
comparar el flujo con los caracteres centinela y la lectura debe construir
recursivamente ambos subárboles.
*/

template <class T>
void leer_arbol_rec(istream& in, bintree<T>& a) {
    T dato;
    if (!(in >> dato))
        return;

    if (dato == T('x') || dato == T('#')) {
        a = bintree<T>();
    } else {
        bintree<T> izq, der;
        leer_arbol_rec(in, izq);
        leer_arbol_rec(in, der);

        a = bintree<T>(dato);
        a.insert_left(a.root(), izq);
        a.insert_right(a.root(), der);
    }
}

template <class T>
istream& operator>>(istream& in, bintree<T>& a) {
    leer_arbol_rec(in, a);
    return in;
}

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
