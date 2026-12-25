/*
Ejercicio 5. Construir una lista de listas
Fuente: ej-listas.pdf, página 19.

Dada una lista de enteros, implementar una función:

list<list<int>> construye_lista(list<int>& L);

que construya a partir de la lista de entrada L, una lista ordenada de
listas, de forma que en la lista resultante los elementos que sean iguales
se agrupen en la misma sublista.

Ejemplo del PDF: Si L = {1,3,4,5,6,3,2,1,4,5,5,5,1,1,7}, la salida sería:
salida = {{1,1,1,1}, {2}, {3,3}, {4,4}, {5,5,5,5}, {6}, {7}}.
La salida del PDF omite un 5, aunque aparece cuatro veces en la entrada.
*/

#include <iostream>
#include <list>

using namespace std;

list<list<int>> construye_lista(list<int>& L);

int main() {
    list<int> L{1, 3, 4, 5, 6, 3, 2, 1, 4, 5, 5, 5, 1, 1, 7};
    const auto salida = construye_lista(L);

    // Salida esperada.
    // Grupos: {1,1,1,1} {2} {3,3} {4,4} {5,5,5,5} {6} {7}
    cout << "Grupos:";
    for (const auto& grupo : salida) {
        cout << " {";
        for (auto it = grupo.begin(); it != grupo.end(); ++it) {
            if (it != grupo.begin()) {
                cout << ',';
            }
            cout << *it;
        }
        cout << '}';
    }
    cout << '\n';
    const list<list<int>> esperado{{1, 1, 1, 1}, {2}, {3, 3}, {4, 4}, {5, 5, 5, 5}, {6}, {7}};
    return salida == esperado ? 0 : 1;
}
