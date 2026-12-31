/*
Ejercicio 6. Multi-intersección
Fuente: ej-listas.pdf, página 22.

Implementar una función:

list<int> multi_interseccion(list<int> L1, list<int> L2);

que dadas 2 listas con elementos repetidos y ordenadas L1 y L2, calcule su
multi-intersección y la devuelva en otra lista.

La multi-intersección se construye con los elementos que están en ambas
listas repetidos tantas veces como estén repetidos en la lista en que
menos se repitan.

Ejemplo: Si L1 = {2,2,3,3} y L2 = {1,2,3,3,3,4},
el resultado es: {2,3,3}.
*/

#include <iostream>
#include <algorithm>
#include <iterator>
#include <list>

using namespace std;

list<int> multi_interseccion(list<int> L1, list<int> L2){
    list<int> sol;
    set_intersection(L1.begin(), L1.end(), L2.begin(), L2.end(), back_inserter(sol));
    return sol;
};

int main() {
    const list<int> L1{2, 2, 3, 3};
    const list<int> L2{1, 2, 3, 3, 3, 4};
    auto salida = multi_interseccion(L1, L2);

    // Salida esperada.
    // Resultado: 2 3 3
    cout << "Resultado:";
    for (int valor : salida) {
        cout << ' ' << valor;
    }
    cout << '\n';
    salida.sort();
    return salida == list<int>{2, 3, 3} ? 0 : 1;
}
