/**
 * EJERCICIO 8. Extracción por frecuencia exacta
 * Fuente: teoria/6.2-ej-set&map.pdf, página 26 (desarrollo: páginas 27-28).
 *
 * Implementar una función:
 *
 * void solo_en_2(vector<set<int>>& VS, set<int>& S1);
 *
 * que, dado un vector de conjuntos de enteros VS, encuentre el conjunto
 * S1 de todos aquellos elementos que están exactamente en dos de ellos.
 *
 * Por ejemplo, si:
 * VS = [{0,1,2,3}, {1,3,4,5}, {1,3,6,7}, {2,4,7,9}, {0,7,8,9}]
 * entonces S1 = {0,2,4,9}.
 */

#include <iostream>
#include <set>
#include <vector>

using namespace std;

void solo_en_2(vector<set<int>>& VS, set<int>& S1);

int main() {
    struct Caso {
        vector<set<int>> conjuntos;
        set<int> esperado;
    };

    vector<Caso> casos{
        {{{0, 1, 2, 3}, {1, 3, 4, 5}, {1, 3, 6, 7}, {2, 4, 7, 9}, {0, 7, 8, 9}}, {0, 2, 4, 9}},
        {{{}, {-1, 0, 3}, {-1, 3}, {3}}, {-1}},
        {{{1, 2}}, {}}
    };

    bool correcto = true;
    int numero = 1;
    for (auto& caso : casos) {
        set<int> resultado;
        solo_en_2(caso.conjuntos, resultado);
        const bool coincide = resultado == caso.esperado;
        cout << "Caso " << numero++ << ':';
        for (int valor : resultado) {
            cout << ' ' << valor;
        }
        cout << (coincide ? " (correcto)\n" : " (resultado distinto del esperado)\n");
        correcto = correcto && coincide;
    }
    return correcto ? 0 : 1;
}
