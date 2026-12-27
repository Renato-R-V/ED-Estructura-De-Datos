/*
Ejercicio 4. Subsecuencia
Fuente: ej-listas.pdf, página 16.

Implementar una función:

void subsecuencia(list<int>& L);

que dada una lista de enteros, elimine todos aquellos que no sean mayores
que todos los anteriores.

Ejemplo: Si L = {1,3,4,2,4,7,7,1}, queda como L = {1,3,4,7}.
*/

#include <iostream>
#include <list>
#include <iterator>

using namespace std;

void subsecuencia(list<int>& L){

    for(auto it1 = L.begin(); next(it1) != L.end(); /* ++it revienta el programa*/){

        auto it2 = it1;
        if((*it1 >= *(++it2))){
            L.erase(it2);
            // no avanzas porque borras
        }else{
            it1++;
        }
    }
};


int main() {
    list<int> L{1, 3, 4, 2, 4, 7, 7, 1};
    subsecuencia(L);

    // Salida esperada.
    // Resultado: 1 3 4 7
    cout << "Resultado:";
    for (int valor : L) {
        cout << ' ' << valor;
    }
    cout << '\n';
    return L == list<int>{1, 3, 4, 7} ? 0 : 1;
}
