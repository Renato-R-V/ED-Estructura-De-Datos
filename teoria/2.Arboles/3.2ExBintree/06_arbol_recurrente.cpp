/*
Ejercicio 6. Árbol recurrente
Fuente: 4.ej-bintree.pdf, página 16.

Devolver true si T es recurrente y false en caso contrario. El árbol
ha de ser homogéneo (cada nodo tiene cero o dos hijos), y la etiqueta
de cada nodo interior ha de ser la suma de las etiquetas de sus hijos.
*/

#include <iostream>
#include "fic-bintree/bintree.h"

bool is_recurrent_tree(bintree<int>& T){
    
};

int main() {
    bintree<int> t1(12);
    t1.insert_left(t1.root(), 5);
    t1.insert_right(t1.root(), 7);
    t1.insert_left(t1.root().right(), 3);
    t1.insert_right(t1.root().right(), 4);

    bintree<int> t2(8);
    t2.insert_left(t2.root(), 7);
    t2.insert_right(t2.root(), 2);
    t2.insert_left(t2.root().left(), 4);
    t2.insert_right(t2.root().left(), 3);

    bintree<int> t3(12);
    t3.insert_left(t3.root(), 9);
    t3.insert_right(t3.root(), 3);
    t3.insert_left(t3.root().left(), 4);
    t3.insert_right(t3.root().left(), 5);
    t3.insert_left(t3.root().right(), 8);
    t3.insert_right(t3.root().right(), 7);

    const bool recurrente1 = is_recurrent_tree(t1);
    const bool recurrente2 = is_recurrent_tree(t2);
    const bool recurrente3 = is_recurrent_tree(t3);

    // Salida esperada al ejecutar:
    // T1: true
    // T2: false
    // T3: false
    std::cout << std::boolalpha
              << "T1: " << recurrente1 << '\n'
              << "T2: " << recurrente2 << '\n'
              << "T3: " << recurrente3 << '\n';

    return recurrente1 && !recurrente2 && !recurrente3 ? 0 : 1;
}
