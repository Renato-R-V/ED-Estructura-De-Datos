/**
 * EJERCICIO 4. Filtrado avanzado de maps
 * Fuente: teoria/6.2-ej-set&map.pdf, página 13 (desarrollo: páginas 14-15).
 *
 * Implementar una función:
 *
 * void corta_map(map<int, list<int>>& M, int p, int q);
 *
 * que elimine todas las claves y todos los elementos de las listas
 * asociadas que no están en el rango [p,q): p está incluido y q no.
 *
 * Aunque una clave no se elimine por estar en el rango, también se deben
 * eliminar los elementos de su lista asociada que no estén en el rango.
 * Si la lista queda vacía, la clave también debe ser eliminada.
 *
 * No se pueden usar contenedores auxiliares.
 *
 * Por ejemplo, si:
 * M = {1 -> (2,3,4), 5 -> (6,7,8), 8 -> (4,5), 3 -> (1,3,7)}
 * entonces corta_map(M, 1, 6) debe dejar:
 * M = {1 -> (2,3,4), 3 -> (1,3)}.
 *
 * La clave 5 se elimina aunque pertenece al rango, porque su lista queda
 * vacía al filtrar sus elementos.
 */

#include <list>
#include <map>

using namespace std;

int main() {
}
