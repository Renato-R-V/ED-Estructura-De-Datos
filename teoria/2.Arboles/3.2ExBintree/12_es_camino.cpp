/*
Ejercicio 12. El sufijo de una lista como camino
Fuente: 4.ej-bintree.pdf, página 31.

Determinar si los elementos de L desde q hasta L.end() (excluido)
coinciden con las etiquetas de un camino en T que empieza en n.
La solución de la diapositiva exige terminar en una hoja.
*/

#include <iostream>
#include <iterator>
#include <list>
#include "fic-bintree/bintree.h"

bool es_camino(bintree<int>& T, bintree<int>::node n, std::list<int>& L, std::list<int>::iterator q){
    
    std::list<int> aux(L);
    if( *n == aux.front()) {
        aux.pop_front();
        if(aux.empty()) return true;
    };
    if(!n.right().null()) {
        if(es_camino(T, n.right(), aux, q)) return true;
    }
    if(!n.left().null()){
        if(es_camino(T, n.left(), aux, q)) return true;
    }
    return false;
};

int main() {
    bintree<int> arbol(10);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 2);
    arbol.insert_right(raiz, 6);
    auto nodo6 = raiz.right();
    arbol.insert_left(nodo6, 11);
    arbol.insert_right(nodo6, 4);
    auto nodo11 = nodo6.left();
    arbol.insert_left(nodo11, 12);
    arbol.insert_right(nodo11, 7);
    arbol.insert_right(nodo11.right(), 8);

    std::list<int> camino{10, 6, 11, 7, 8};
    std::list<int> haciaArriba{4, 6, 10};
    const bool resultadoCamino = es_camino(arbol, raiz, camino, camino.begin());
    const bool resultadoSufijo = es_camino(arbol, nodo11, camino, std::next(camino.begin(), 2));
    const bool resultadoHaciaArriba =
        es_camino(arbol, nodo6.right(), haciaArriba, haciaArriba.begin());

    // Salida esperada al ejecutar.
    // 10, 6, 11, 7, 8: true
    // 11, 7, 8 (sufijo desde el nodo 11): true
    // 4, 6, 10: false
    std::cout << std::boolalpha
              << "10, 6, 11, 7, 8: " << resultadoCamino << '\n'
              << "11, 7, 8 (sufijo desde el nodo 11): " << resultadoSufijo << '\n'
              << "4, 6, 10: " << resultadoHaciaArriba << '\n';
    return resultadoCamino && resultadoSufijo && !resultadoHaciaArriba ? 0 : 1;
}
