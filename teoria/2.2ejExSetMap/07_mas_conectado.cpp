/**
 * EJERCICIO 7. El conjunto más conectado
 * Fuente: teoria/6.2-ej-set&map.pdf, página 22 (desarrollo: páginas 23-25).
 *
 * Implementar una función:
 *
 * int mas_conectado(vector<set<int>>& VS);
 *
 * que devuelva el índice j tal que VS[j] sea el conjunto conectado con un
 * mayor número de otros conjuntos de VS. Dos conjuntos están conectados
 * si no son disjuntos, es decir, si su intersección no está vacía.
 *
 * Si varios conjuntos tienen el mismo número máximo de conexiones, debe
 * devolver el primero de ellos (el de menor índice).
 *
 * Ejemplos:
 * VS = [{0}, {1}, {2}, {0,1,2}] devuelve 3.
 * VS = [{0,1,2}, {0}, {1}, {2}] devuelve 0.
 * VS = [{0,6,9}, {5,6,9}, {5}, {1}, {5,9}, {5}, {1,5,7}]
 * devuelve 1.
 */

#include <set>
#include <vector>

using namespace std;

int main() {
}
