/*
Ejercicio 4. Comprobar si un árbol es de búsqueda
Fuente: 4.ej-bintree.pdf, página 10.

Devolver true si A es un árbol binario de búsqueda y false en caso
contrario. Para cada nodo, las etiquetas de su subárbol izquierdo
han de ser menores y las del derecho, mayores.
*/

#include <iostream>
#include "fic-bintree/bintree.h"

bool esABB(bintree<int>& A){
    bintree<int>::node un_n = A.root();
    while( !un_n.right().null() || !un_n.left().null()){

        if(!un_n.right().null()){
            if(*un_n > *un_n.right()) return false;
            
            bintree<int> aux;
            aux.assign_subtree( A, un_n.right() ); // A.prune_right(un_n, aux);
            if( !esABB(aux) ) return false;
        }
        
        if(!un_n.left().null()){
            if(*un_n < *un_n.left()) return false;
            un_n = un_n.left();
        }else {
            break;
        }
    }
    return true;
};

int main() {
    bintree<int> incorrecto(10);
    auto raiz = incorrecto.root();
    incorrecto.insert_left(raiz, 7);
    incorrecto.insert_right(raiz, 15);
    incorrecto.insert_left(raiz.left(), 6);
    incorrecto.insert_right(raiz.left(), 9);
    incorrecto.insert_left(raiz.left().left(), 5);
    incorrecto.insert_right(raiz.left().right(), 8);

    bintree<int> correcto(10);
    raiz = correcto.root();
    correcto.insert_left(raiz, 7);
    correcto.insert_right(raiz, 15);
    correcto.insert_left(raiz.left(), 3);
    correcto.insert_right(raiz.left(), 8);
    correcto.insert_left(raiz.left().left(), 1);
    correcto.insert_right(raiz.left().left(), 4);
    correcto.insert_left(raiz.right(), 12);
    correcto.insert_right(raiz.right(), 20);
    correcto.insert_right(raiz.right().left(), 14);

    // Salida esperada al ejecutar:
    // Primer árbol: false
    // Segundo árbol: true
    const bool primero = esABB(incorrecto);
    const bool segundo = esABB(correcto);
    std::cout << std::boolalpha
              << "Primer árbol: " << primero << '\n'
              << "Segundo árbol: " << segundo << '\n';
    return !primero && segundo ? 0 : 1;
}
