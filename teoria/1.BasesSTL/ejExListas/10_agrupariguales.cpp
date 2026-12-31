/*
Ejercicio 10. Agrupar iguales (alternativo al ejercicio 5)
Fuente: ej-listas.pdf, página 34.

Dada una lista de enteros L con elementos repetidos, implementar una función:

list<list<int>> agrupariguales(const list<int>& L);

que construya a partir de ella una lista ordenada de listas, de forma que
en la lista resultado los elementos iguales se agrupen en la misma sublista.
No puede usarse ningún algoritmo de ordenación, ni la librería algorithm
y como estructura auxiliar solo se permite usar el tipo list.

Ejemplo del PDF: Si L = {1,3,4,5,6,3,2,1,4,5,5,1,1}, debe devolver
LL = {{1,1,1,1}, {2}, {3,3}, {4,4}, {5,5,5}, {6}}.
La salida del PDF omite un 1, aunque aparece cuatro veces en la entrada.
*/

#include <iostream>
#include <algorithm>
#include <list>

using namespace std;

int min_element(const list<int>& L){
    int min = L.front();
    for (int x : L){
        if(min > x) min = x;
    }
    return min;
}
list<list<int>> agrupariguales(const list<int>& L){
    if(L.empty()) return {};
    
    list<list<int>> sol;

    list<int> aux(L);

    while( !aux.empty()){

        int val = min_element(aux);
        int c = aux.remove(val);

        list<int> aux2(c, val);

        sol.push_back(aux2);
    }
    return sol;
};

int main() {
    const list<int> L{1, 3, 4, 5, 6, 3, 2, 1, 4, 5, 5, 1, 1};
    const auto salida = agrupariguales(L);

    // Salida esperada.
    // Grupos: {1,1,1,1} {2} {3,3} {4,4} {5,5,5} {6}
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
    const list<list<int>> esperado{{1, 1, 1, 1}, {2}, {3, 3}, {4, 4}, {5, 5, 5}, {6}};
    return salida == esperado ? 0 : 1;
}
