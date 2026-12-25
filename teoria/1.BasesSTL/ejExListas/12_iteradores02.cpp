/*
Listas e iteradores. Ejercicio 2
Fuente: ej-listas.pdf, página 42; opciones en la página 44.

Dada la lista L = (1,5,7,9,4). ¿Cuál de las siguientes opciones es válida
después de aplicar las siguientes operaciones?

q = L.begin();
p = q++;
p++;
q++;
p = L.erase(p);

(a) *p = 1 y q es inválido
(b) *p = 7 y *q = 7
(c) *p = 7 y q es inválido
(d) *p = 9 y *q = 5
*/

#include <iostream>
#include <list>

using namespace std;

int main() {
    list<int> L{1, 5, 7, 9, 4};
    list<int>::iterator p, q;
    q = L.begin();
    p = q++;
    p++;
    q++;
    p = L.erase(p);

    // Salida esperada de la opción (b): *p = 7, *q = 7.
    cout << "*p = " << *p << ", *q = " << *q << '\n';
    return p == q && *p == 7 && L == list<int>{1, 7, 9, 4} ? 0 : 1;
}
