/*
Ejercicio 3. Camino de suma mínima
Fuente: 4.ej-bintree.pdf, página 7.

Devolver las etiquetas del camino desde la raíz hasta una hoja cuya suma
sea mínima. Incluir la raíz y la hoja en la lista. No usar iteradores.
*/

#include <iostream>
#include <list>
#include <stack>
#include <utility>
#include <limits>
#include "fic-bintree/bintree.h"

pair<int, list<int>> caminomen_nodo(bintree<int>::node n){
    if( n.null() ){
        return pair<int, list<int>>(
            numeric_limits<int>::max(),
            list<int>()
        );
    } else if ( n.left().null() && n.right().null()){
        return pair<int, list<int>>(
            *n,
            list<int>(1, *n)
        ); 
    }
}

std::list<int> caminodemenores(const bintree<int>& A){
    
};

int main() {
    bintree<int> arbol(1);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 14);
    arbol.insert_right(raiz, 5);
    arbol.insert_left(raiz.left(), 77);
    arbol.insert_right(raiz.left(), 6);
    arbol.insert_left(raiz.right(), 109);
    arbol.insert_left(raiz.left().right(), 3);
    arbol.insert_right(raiz.left().right(), 8);

    // Salida esperada al ejecutar: Camino: 1 14 6 3
    const std::list<int> camino = caminodemenores(arbol);
    std::cout << "Camino:";
    for (int etiqueta : camino) {
        std::cout << ' ' << etiqueta;
    }
    std::cout << '\n';
    return camino == std::list<int>{1, 14, 6, 3} ? 0 : 1;
}
