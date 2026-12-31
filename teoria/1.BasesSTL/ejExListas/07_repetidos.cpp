/*
Ejercicio 7. Elementos repetidos
Fuente: ej-listas.pdf, página 25.

Implementar una función:

list<int> repetidos(list<int>& L);

que dada una lista L, devuelva otra lista R conteniendo los elementos
repetidos de L. Si no hay elementos repetidos, R será una lista vacía.

Ejemplo: Si L = {5,2,7,2,5,5,1}, quedaría R = {2,5}.
*/

#include <iostream>
#include <list>

using namespace std;

list<int> repetidos(list<int>& L){
    list<int> Laux(L), Lsol;
    if( !Laux.empty()) {
        while(!Laux.empty()){
            int val = Laux.front();
            if( (Laux.remove(val)) > 1 )
            Lsol.push_back(val);
        }
    }
    return Lsol;
};

int main() {
    list<int> L{5, 2, 7, 2, 5, 5, 1};
    auto salida = repetidos(L);

    // Una salida esperada es Resultado: 2 5.
    cout << "Resultado:";
    for (int valor : salida) {
        cout << ' ' << valor;
    }
    cout << '\n';
    salida.sort();
    return salida == list<int>{2, 5} ? 0 : 1;
}
