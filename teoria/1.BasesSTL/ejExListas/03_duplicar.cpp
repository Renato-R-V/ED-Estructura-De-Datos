/*
Ejercicio 3. Duplicar una lista
Fuente: ej-listas.pdf, página 13.

Implementar una función:

void duplicar(const list<int>& lista_inicial, list<int>& lista_final);

que duplique el tamaño de una lista inicial rellenando los elementos de
la siguiente forma: tras el primero se pone el último, tras el segundo,
el penúltimo y así sucesivamente hasta poner tras el último elemento el
primero.

Ejemplo: Si lista_inicial = {5,2,3,4}, entonces
lista_final = {5,4,2,3,3,2,4,5}.
*/

#include <iostream>
#include <list>

using namespace std;

void duplicar(const list<int>& lista_inicial, list<int>& lista_final){
    list<int> aux(lista_inicial);
    aux.reverse(); // se haria con push_back recorrido orden inverso
    auto it2 = lista_inicial.begin();
    for(auto it1 = aux.begin(); it1 != aux.end(); ++it1){
        aux.insert(it1, *it2);
        ++it2;
    }
    lista_final = aux;
};

int main() {
    const list<int> entrada{5, 2, 3, 4};
    list<int> salida;
    duplicar(entrada, salida);

    // Salida esperada.
    // Resultado: 5 4 2 3 3 2 4 5
    cout << "Resultado:";
    for (int valor : salida) {
        cout << ' ' << valor;
    }
    cout << '\n';
    return salida == list<int>{5, 4, 2, 3, 3, 2, 4, 5} ? 0 : 1;
}
