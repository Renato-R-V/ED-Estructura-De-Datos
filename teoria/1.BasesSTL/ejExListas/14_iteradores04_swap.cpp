/*
Listas e iteradores. Ejercicio 4. Intercambiar elementos
Fuente: ej-listas.pdf, páginas 48 y 49.

La función:

void swap(list<int>& L, list<int>::iterator p) {
    int x;
    list<int>::iterator q;
    // ...
}

debe intercambiar el elemento en la posición p con el de la posición
siguiente q (suponiendo que p, q son válidos). ¿Cuál de los siguientes
fragmentos de código sería el correcto para completar la función?

(a) q = p; x = *++q; L.erase(q); L.insert(p, x);
(b) x = *++p; p = L.erase(p); L.insert(p, x);
(c) x = *++p; L.erase(p); L.insert(p, x);
(d) x = *p; p = L.erase(p); L.insert(p, x);
*/

#include <iostream>
#include <list>

using namespace std;

void swap(list<int>& L, list<int>::iterator p);

int main() {
    // Ejemplo de la página 48 con A = 7 y B = 6.
    list<int> L{4, 7, 6, 5, 3};
    auto p = L.begin();
    ++p;
    swap(L, p);

    // Salida esperada.
    // Resultado: 4 6 7 5 3
    cout << "Resultado:";
    for (int valor : L) {
        cout << ' ' << valor;
    }
    cout << '\n';
    return L == list<int>{4, 6, 7, 5, 3} ? 0 : 1;
}
