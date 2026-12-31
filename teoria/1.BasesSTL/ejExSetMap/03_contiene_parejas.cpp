/**
 * EJERCICIO 3. Cobertura de pares combinatorios
 * Fuente: teoria/6.2-ej-set&map.pdf, página 10 (desarrollo: páginas 11-12).
 *
 * Implementar una función:
 *
 * bool contiene_parejas(vector<set<int>>& sw, int n);
 *
 * que devuelva true si cada par de enteros (j, k), con 0 <= j < k < n,
 * está contenido en al menos uno de los conjuntos de sw. Los dos enteros
 * de cada pareja deben aparecer juntos en un mismo conjunto.
 *
 * Por ejemplo, si:
 * sw[0] = {0,1,2,3,4}
 * sw[1] = {0,1,5,6,7}
 * sw[2] = {2,3,4,5,6,7}
 * entonces contiene_parejas(sw, 8) debe devolver true.
 *
 * Por otra parte, si:
 * sw[0] = {0,2,3,4}
 * sw[1] = {0,1,5,7}
 * sw[2] = {2,3,5,6,7}
 * entonces los pares (0,6), (1,2), (1,3), (1,4), (1,6), (4,5), (4,6)
 * y (4,7) no están en ningún conjunto. En este caso,
 * contiene_parejas(sw, 8) debe devolver false.
 */

#include <iostream>
#include <set>
#include <vector>

using namespace std;

bool contiene_parejas(vector<set<int>>& sw, int n);

int main() {
    vector<set<int>> todas{{0, 1, 2, 3, 4}, {0, 1, 5, 6, 7}, {2, 3, 4, 5, 6, 7}};
    vector<set<int>> faltan{{0, 2, 3, 4}, {0, 1, 5, 7}, {2, 3, 5, 6, 7}};
    vector<set<int>> separados{{0}, {1}};
    vector<set<int>> sin_parejas{{0}};

    const bool caso_todas = contiene_parejas(todas, 8);
    const bool caso_faltan = contiene_parejas(faltan, 8);
    const bool caso_separados = contiene_parejas(separados, 2);
    const bool caso_sin_parejas = contiene_parejas(sin_parejas, 1);

    cout << boolalpha
         << "Todas las parejas cubiertas = " << caso_todas << " (esperado: true)\n"
         << "Faltan parejas = " << caso_faltan << " (esperado: false)\n"
         << "Pareja en conjuntos distintos = " << caso_separados << " (esperado: false)\n"
         << "Sin parejas para n = 1: " << caso_sin_parejas << " (esperado: true)\n";

    return caso_todas && !caso_faltan && !caso_separados && caso_sin_parejas ? 0 : 1;
}
