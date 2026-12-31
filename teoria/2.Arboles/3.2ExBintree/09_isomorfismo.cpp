/*
Ejercicio 9. Isomorfismo de árboles
Fuente: 4.ej-bintree.pdf, página 23.

Determinar si se puede obtener en B2 la estructura de B1 mediante
intercambios de los subárboles izquierdo y derecho de sus nodos.
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include "fic-bintree/bintree.h"

using namespace std;
using node = bintree<int>::node;

bool btisomorph(bintree<int>& B1, bintree<int>& B2){
    node n_actual1 = B1.root();
    node n_actual2 = B2.root();

    while(!n_actual1.left().null() || !n_actual1.right().null()){
        if(!n_actual1.right().null()) {
            if(n_actual2.left().null()){
                return false;
            }else{
                if(*n_actual1.right()!=*n_actual2.left()) return false;
            }
            bintree<int> aux1, aux2;
            aux1.assign_subtree(B1, n_actual1.right());
            aux2.assign_subtree(B1, n_actual2.left());
            if(btisomorph(aux1, aux2) == false) return false;
        }
        if(!n_actual1.left().null()){
            if(n_actual2.right().null()){
                return false;
            }else{
                if(*n_actual1.left()!=*n_actual2.right()) return false;
            }

            n_actual1=n_actual1.left();
        }else{
            return true;
        }
    }
}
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

// NO ES VALIDO LO SIGUIENTE:

// using inorder_iterator = bintree<int>::inorder_iterator;
// bool btisomorph(bintree<int>& B1, bintree<int>& B2){
//     vector<int> result1, result2;
//     for(inorder_iterator it= B1.begin_inorder(); it != B1.end_inorder(); ++it ){
//         result1.push_back(*it);
//     }
//     for(inorder_iterator it= B2.begin_inorder(); it != B2.end_inorder(); ++it ){
//         result2.push_back(*it);
//     }
//     reverse(result2.begin(), result2.end());
//     return result1 == result2;
// };


// Árbol A:        Árbol B:

//     2              1
//    / \             /
//   1   3           2
//                  /
//                 3