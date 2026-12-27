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


int numerocaminos(int k_objetivo, int k_camino, bintree<int>::node n){
    // empieza en el nodo n
    // cada camino es hacia abajo de ese nodo n HASTA el final
        // no se frena cuando llega a k, sino cuando llega hasta abajo

    /*
    la clase iterador esta hecha para comparar valores de los nodos
    no los nodos, por lo que no nos sirve
    */

    int contador = 0;
    k_camino = *(n) + k_camino;
    
    //------------------------------------
    // se evalua si estamos al final
    if( n.left().null() && n.right().null() ){
        if( k_camino == k_objetivo){
            contador++;
        }
    }
    //-------------------------------------
    // continuar sumando (de abajo a arriba)
    if( !n.left().null() ){
        contador += numerocaminos(k_objetivo, k_camino, n.left());
    }
    if( !n.right().null() ){
        contador += numerocaminos(k_objetivo, k_camino, n.right());
    }

    return contador;
};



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
    const int resultado = numerocaminos(15, 0, raiz);
    std::cout << resultado << '\n';
    return resultado == 2 ? 0 : 1;
}

// OTRA FORMA INTERESANTE SIN RECURSIVIDAD
// la idea de usar stack es para no tener que usar parent para volver

// int numerocaminos_iterativo(int k, int k_camino, bintree<int>::node n) {
//     if (n.null()) {
//         return 0;
//     }

//     std::stack<std::pair<bintree<int>::node, int>> pendientes;
//     pendientes.emplace(n, k_camino);
//     int contador = 0;

//     while (!pendientes.empty()) {
//         const auto entrada = pendientes.top();
//         pendientes.pop();

//         const auto nodo = entrada.first;
//         const int suma = entrada.second + *nodo;
//         const auto izquierdo = nodo.left();
//         const auto derecho = nodo.right();

//         if (izquierdo.null() && derecho.null() && suma == k) {
//             ++contador;
//         }

//         if (!derecho.null()) {
//             pendientes.emplace(derecho, suma);
//         }

//         if (!izquierdo.null()) {
//             pendientes.emplace(izquierdo, suma);
//         }
//     }

//     return contador;
// }
