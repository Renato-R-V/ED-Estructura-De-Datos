/*
Listas e iteradores. Ejercicio 3
Fuente: 5.2-.ej-listas.pdf, página 45.

Sea L una lista conteniendo los elementos (1,3,5).
Se aplica sobre ella el siguiente código:

list<int>::iterator p, q, r;
p = L.begin();
q = p++;
r = L.erase(p);

¿Cuál de estas opciones es verdadera?

(a) *p = 3, *r = 5, *q = 1
(b) p es inválido, *r = 5, *q = 3
(c) p es inválido, *r = 5, *q = 1
(d) p es inválido, *r = 5, q es inválido
*/

#include <iostream>
#include <list>

using namespace std;

int main() {
}
