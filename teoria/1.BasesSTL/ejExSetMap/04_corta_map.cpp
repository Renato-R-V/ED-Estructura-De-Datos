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

#include <iostream>
#include <list>
#include <map>
#include <algorithm>

using namespace std;

void corta_map(map<int, list<int>>& M, int p, int q){

    for( pair<const int,list<int>>& pair : M){
        list<int>& l = pair.second;
        pair.second.remove_if( [p,q](int x){ return x<p || x>=q;} );
    }
    
    auto it = M.begin();
    while(it != M.end()){
        if (it->first < p || it->first >= q || it->second.empty()) {
            it = M.erase(it);
        } else {
            ++it;
        }
    }
};

int main() {
    map<int, list<int>> ejemplo{
        {1, {2, 3, 4}}, {5, {6, 7, 8}}, {8, {4, 5}}, {3, {1, 3, 7}}
    };
    const map<int, list<int>> esperado{{1, {2, 3, 4}}, {3, {1, 3}}};
    corta_map(ejemplo, 1, 6);
    if (ejemplo != esperado) {
        cerr << "Falló el ejemplo del enunciado. Deben quedar 1 -> (2, 3, 4) y 3 -> (1, 3).\n";
        return 1;
    }

    map<int, list<int>> limites{
        {-3, {-1}}, {-2, {1, -2, 2, 1, -3}}, {0, {}}, {1, {2, 3}}, {2, {0}}
    };
    const map<int, list<int>> esperado_limites{{-2, {1, -2, 1}}};
    corta_map(limites, -2, 2);
    if (limites != esperado_limites) {
        cerr << "Falló la prueba de límites. Debe quedar -2 -> (1, -2, 1).\n";
        return 1;
    }

    cout << "Pruebas superadas.\n";
    return 0;
}
