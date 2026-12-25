/*
Ejercicio 1. Dividir una lista
Fuente: ej-listas.pdf, página 2.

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


int main() {
    const list<int> entrada{1, 3, 4, 14, 11, 9, 7, 16, 25, 19, 7, 8, 9};
    const int k = 8;
    const auto menor = [k](int valor) { return valor < k; };
    void (*variantes[])(list<int>&, int) = {agruparmenork1, agrupamenork2, agrupamenork3};

    // Una salida esperada es 1 3 4 7 7 9 11 16 25 19 14 8 9.
    // Se admite cualquier orden dentro de cada grupo.
    bool correcto = true;
    int numero = 1;
    for (auto variante : variantes) {
        list<int> resultado = entrada;
        variante(resultado, k);
        cout << "Variante " << numero++ << ':';
        for (int valor : resultado) {
            cout << ' ' << valor;
        }
        cout << '\n';

        if (!is_partitioned(resultado.begin(), resultado.end(), menor)
            || resultado.size() != entrada.size()
            || !is_permutation(entrada.begin(), entrada.end(), resultado.begin())) {
            correcto = false;
        }
    }
    return correcto ? 0 : 1;
}
