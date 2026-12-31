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

#include <iostream>
#include <map>
#include <set>
#include <vector>

using namespace std;

void contar(const vector<set<int>>& V, map<int, int>& veces){
    for( const set<int>& s : V){
        for( const int elem : s){
            veces[elem]++;
        }
    }
};

int main() {
    const vector<set<int>> ejemplo{{1, 2, 3}, {2, 4}, {3, 4, 5, 9}};
    const map<int, int> esperado{{1, 1}, {2, 2}, {3, 2}, {4, 2}, {5, 1}, {9, 1}};
    map<int, int> veces;
    contar(ejemplo, veces);
    if (veces != esperado) {
        cerr << "Falló el conteo del ejemplo del enunciado.\n";
        return 1;
    }

    const vector<set<int>> con_vacios{{}, {-2, 0}, {}, {-2, 3}};
    const map<int, int> esperado_con_vacios{{-2, 2}, {0, 1}, {3, 1}};
    map<int, int> veces_con_vacios;
    contar(con_vacios, veces_con_vacios);
    if (veces_con_vacios != esperado_con_vacios) {
        cerr << "Falló el conteo con conjuntos vacíos. Se esperan -2 -> 2, 0 -> 1 y 3 -> 1.\n";
        return 1;
    }

    cout << "Pruebas superadas.\n";
    return 0;
}
