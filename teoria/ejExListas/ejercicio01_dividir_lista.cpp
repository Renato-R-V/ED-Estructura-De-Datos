/*
Ejercicio 1. Dividir una lista
Fuente: 5.2-.ej-listas.pdf, página 2.

Usando el TDA list, construir una función:

void dividir_lista(list<int>& L, int k);

que agrupe en la primera parte de la lista los elementos menores que k
y en la segunda los mayores o iguales.

Ejemplo: si L = {1,3,4,14,11,9,7,16,25,19,7,8,9} y k = 8 debe quedar
L = {1,3,4,7,7,9,11,16,25,19,14,8,9}.

Restricciones: No se permite usar estructuras auxiliares, han de usarse
iteradores y la función ha de ser O(n).
*/

#include <iostream>
#include <algorithm>
#include <list>

using namespace std;

// logica de iteradores
void agruparmenork1(list<int>& L, int k){
    list<int>::iterator p1 = L.begin();
    list<int>::iterator p2 = L.end();

    while(p1 != p2){
    
        if(*p1<k){
            ++p1;
        } else {
            --p2;
            if (p1 != p2) {
                iter_swap(p1, p2);
            }        
        }
    }
}

// usando splice de una lista a esa MISMA lista
void agrupamenork2(list<int>& L, int k){
    for(auto p = L.begin(); p != L.end(); ){
        if(*p < k) {
            // Avanzamos p antes de mover el nodo que señalaba.
            L.splice(L.begin(), L, p++);
        } else {
            ++p;
        }
    }
}

void agrupamenork3(list<int>& L, int k){
    partition(L.begin(), L.end(), [k](int x) { return x < k; });
}


int main(){
    list<int> L = {1, 3, 4, 14, 11, 9, 7, 16, 25, 19, 7, 8, 9};
    agruparmenork1(L, 8);
    return 0;
}
