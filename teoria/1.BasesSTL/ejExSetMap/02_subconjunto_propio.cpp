/**
 * EJERCICIO 2. Subconjuntos propios consecutivos
 * Fuente: teoria/6.2-ej-set&map.pdf, página 6 (desarrollo: páginas 7-9).
 *
 * Dado un vector de conjuntos vector<set<int>> L, implementar una función:
 *
 * bool subconjunto_propio(vector<set<int>>& L);
 *
 * que devuelva true si los conjuntos del vector L son subconjuntos propios
 * en forma consecutiva. Es decir, si L = (A0, A1, ..., An-1), debe ocurrir
 * que Aj sea un subconjunto propio de Aj+1 para j = 0, ..., n-2.
 *
 * A es subconjunto propio de B cuando todos los elementos de A pertenecen
 * a B y, además, A != B.
 *
 * Ejemplos:
 * L = [{1,2,3}, {1,2,3,4}, {1,2,3,4,6}] devuelve true.
 * L = [{1,2,3}, {1,2,3,4}, {1,3,4,6}]   devuelve false.
 */

#include <set>
#include <vector>

using namespace std;

int main() {
}
