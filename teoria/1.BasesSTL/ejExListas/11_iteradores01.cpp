/*
Listas e iteradores. Ejercicio 1
Fuente: ej-listas.pdf, página 39.

Sea L una lista conteniendo los elementos L = (4,7,6,5,3).
Se aplica sobre ella el siguiente código:

list<int>::iterator p, q;
p = L.begin();
q = ++p;
p = ++q;
p = L.erase(p);

¿Cuál de estas opciones es verdadera?

(a) *p = *q = 7
(b) *p = 5; *q = 7
(c) *p = 5 y q es inválido
(d) p y q son inválidos
*/

#include <iostream>
#include <list>

using namespace std;

int main() {
    list<int> L{4, 7, 6, 5, 3};
    list<int>::iterator p, q;
    p = L.begin();
    q = ++p;
    p = ++q;
    p = L.erase(p);

    // Salida esperada de la opción (c): *p = 5, q inválido.
    // q apuntaba al elemento borrado. Consultarlo sería comportamiento indefinido.
    cout << "*p = " << *p << ", q inválido\n";
    return *p == 5 && L == list<int>{4, 7, 5, 3} ? 0 : 1;
}
