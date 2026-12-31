/*
Ejercicio 8. Podar por nivel
Fuente: 4.ej-bintree.pdf, página 20.

Eliminar los nodos de A que estén por debajo del nivel indicado.
Sustituir la etiqueta de cada nodo del nivel indicado por la suma de
las etiquetas de su subárbol original, incluida la del propio nodo.
*/

#include <iostream>
#include <queue>
#include "fic-bintree/bintree.h"

using namespace std;
using node = bintree<int>::node;

int sumar_rama(bintree<int>& subarbol){
    int suma = 0;
    for (auto it = subarbol.begin_preorder();
        it != subarbol.end_preorder(); ++it) {
        suma += *it;
    }
    return suma;
}

void prune_to_level(bintree<int>& A, int level){
    if (A.empty()) return;
    
    queue<node> nv_actual, nv_hijos;
    nv_actual.push(A.root());
    int i = 0;
    while(!nv_actual.empty()){
        node nodo_actual = nv_actual.front();
        nv_actual.pop();
        
        if(i==level){
            bintree<int> aux;
            if(!nodo_actual.left().null()) {
                A.prune_left(nodo_actual, aux);
                *nodo_actual += sumar_rama(aux);
            }
            if(!nodo_actual.right().null()) { 
                A.prune_right(nodo_actual, aux);
                *nodo_actual += sumar_rama(aux);
            }
        }

        if(!nodo_actual.left().null()) nv_hijos.push(nodo_actual.left());
        if(!nodo_actual.right().null()) nv_hijos.push(nodo_actual.right());


        if(nv_actual.empty()){
            nv_actual.swap(nv_hijos);
        }
    }

};


int main() {
    bintree<int> arbol(10);
    arbol.insert_left(arbol.root(), 7);
    arbol.insert_right(arbol.root(), 15);
    arbol.insert_left(arbol.root().left(), 6);
    arbol.insert_right(arbol.root().left(), 9);
    arbol.insert_left(arbol.root().right(), 12);
    arbol.insert_right(arbol.root().right(), 42);

    prune_to_level(arbol, 1);

    // Salida esperada: Árbol podado por niveles: 10 22 69
    std::cout << "Árbol podado por niveles:";
    for (auto nodo = arbol.begin_level(); nodo != arbol.end_level(); ++nodo) {
        std::cout << ' ' << *nodo;
    }
    std::cout << '\n';

    bintree<int> esperado(10);
    esperado.insert_left(esperado.root(), 22);
    esperado.insert_right(esperado.root(), 69);
    return arbol == esperado ? 0 : 1;
}
