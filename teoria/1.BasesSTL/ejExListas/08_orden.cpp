/*
Ejercicio 8. Orden de una lista
Fuente: ej-listas.pdf, página 28.

Implementar una función:

int orden(list<int> L);

que devuelva 1 si la lista de entrada L está ordenada de forma ascendente
de principio a fin, 2 si lo está de forma descendente y 0 si no está ordenada
ni ascendente ni descendentemente.

Ejemplos:
Si L = {1,3,6,7,9}, devuelve 1.
Si L = {8,6,4,3,2}, devuelve 2.
Si L = {6,5,9,8,3}, devuelve 0.
*/

#include <iostream>
#include <list>

using namespace std;

int orden(list<int> L){

    if(L.empty()) return 0;

    bool ascendente = true;
    bool descendiente = true;


    auto it1 = L.begin();
    auto it2 = next(it1);
    while( it2 != L.end() ){

        if(*it1 < *it2) ascendente = false;
        if(*it1 > *it2) descendiente = false;
        //----
        it1=it2;
        it2++;
    }
    bool res;

    if(descendiente) return 1;
    else if(ascendente) return 2;
    else return 0;
};

int main() {
    const int ascendente = orden({1, 3, 6, 7, 9});
    const int descendente = orden({8, 6, 4, 3, 2});
    const int desordenada = orden({6, 5, 9, 8, 3});

    // Salida esperada.
    // Ascendente: 1
    // Descendente: 2
    // Desordenada: 0
    cout << "Ascendente: " << ascendente << '\n'
         << "Descendente: " << descendente << '\n'
         << "Desordenada: " << desordenada << '\n';
    return ascendente == 1 && descendente == 2 && desordenada == 0 ? 0 : 1;
}
