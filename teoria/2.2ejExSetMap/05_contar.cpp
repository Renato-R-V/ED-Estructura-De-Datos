/**
 * EJERCICIO 5. Conteo de ocurrencias simples
 * Fuente: teoria/6.2-ej-set&map.pdf, página 16 (desarrollo: páginas 17-18).
 *
 * Dado un vector de conjuntos vector<set<int>> V, implementar una función:
 *
 * void contar(const vector<set<int>>& V, map<int, int>& veces);
 *
 * que devuelva, a través del map veces, el número de conjuntos en los que
 * aparece cada uno de los elementos presentes en V.
 *
 * Por ejemplo, si:
 * V = [{1,2,3}, {2,4}, {3,4,5,9}]
 * entonces debe devolver:
 * veces = {1 -> 1, 2 -> 2, 3 -> 2, 4 -> 2, 5 -> 1, 9 -> 1}.
 */

#include <map>
#include <set>
#include <vector>

using namespace std;

int main() {
}
