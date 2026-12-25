/*
Ejercicio 2. Agrupar un elemento
Fuente: ej-listas.pdf, página 9.

Usando el TDA List, implementar una función:

void agrupar_elemento(list<int>& entrada, int k);

que agrupe de forma consecutiva en la lista de enteros todas las apariciones
del entero k en la lista a partir de la primera ocurrencia.

Ejemplos:
Si entrada = {1,3,4,1,4} y k = 1, entonces entrada = {1,1,3,4,4}.
Si entrada = {3,1,4,1,4,1,1} y k = 1, entonces entrada = {3,1,1,1,1,4,4}.
*/

#include <iostream>
#include <algorithm>
#include <list>

using namespace std;

// cada vez que queramos REORGANIZAR LISTA (sin usar aux)
// usar find + splice(de la misma lista)

void agruparTodosLosK(list<int>& L, int k){
    auto it1erk = find(L.begin(), L.end(), k);
    auto p = it1erk;

    if(it1erk != L.end()) p++;

    while(p!=L.end()){
        p = find(p, L.end(), k); 
        // si no encuentra nada señala a L.end
        if( p != L.end()){
            L.splice(it1erk, L, p++);
        }
    }
}

int main() {
    list<int> entrada1{1, 3, 4, 1, 4};
    list<int> entrada2{3, 1, 4, 1, 4, 1, 1};
    const int k = 1;
    agruparTodosLosK(entrada1, k);
    agruparTodosLosK(entrada2, k);

    // Salida esperada.
    // Caso 1: 1 1 3 4 4
    // Caso 2: 3 1 1 1 1 4 4
    cout << "Caso 1:";
    for (int valor : entrada1) {
        cout << ' ' << valor;
    }
    cout << "\nCaso 2:";
    for (int valor : entrada2) {
        cout << ' ' << valor;
    }
    cout << '\n';
    return entrada1 == list<int>{1, 1, 3, 4, 4}
        && entrada2 == list<int>{3, 1, 1, 1, 1, 4, 4} ? 0 : 1;
}
