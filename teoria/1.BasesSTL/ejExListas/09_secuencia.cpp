/*
Ejercicio 9. Secuencia contenida en otra lista
Fuente: ej-listas.pdf, página 31.

Implementar una función:

bool secuencia(list<int>& L1, list<int>& L2);

que tenga como entrada dos listas de enteros L1 y L2 y devuelva 1 si L1 está
contenida en L2 (elementos iguales, consecutivos y en el mismo orden)
y 0 en otro caso.

Ejemplos:
Si L1 = {1,2,3} y L2 = {0,1,2,3}, devuelve 1.
Si L1 = {1,2,3} y L2 = {1,2,2,3}, devuelve 0.
*/

#include <iostream>
#include <list>
#include <algorithm>

using namespace std;

bool secuencia(const list<int>& LA, const list<int>& LB){
    if(LA.empty() || LB.empty()) return false;

    
    auto it1 = LB.begin();
    auto it2 = find( it1, LB.end(), LA.front());

    while(it2 != LB.end()){

        it1 = it2;
        bool coinciden = true;
        for( int x : LA ){
            
            if(it2 == LB.end()) return false;

            if( *it2 == x && coinciden ){
                coinciden = true;
            }else{
                coinciden = false;
            }
            it2++;
        }
        if(coinciden == true) return true;

        it2 = find( ++it1, LB.end(), LA.front() );
    }
    return false;
};


int main() {
    list<int> patron1{1, 2, 3};
    list<int> lista1{0, 1, 2, 3};
    list<int> patron2{1, 2, 3};
    list<int> lista2{1, 2, 2, 3};
    const bool caso1 = secuencia(patron1, lista1);
    const bool caso2 = secuencia(patron2, lista2);

    // Salida esperada.
    // Caso 1: 1
    // Caso 2: 0
    cout << "Caso 1: " << caso1 << '\n'
         << "Caso 2: " << caso2 << '\n';
    return caso1 && !caso2 ? 0 : 1;
}
