/*
Listas e iteradores. Ejercicio 1
Fuente: 5.2-.ej-listas.pdf, página 39.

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
}
