/**
 * EJERCICIO 6. Intersección global
 * Fuente: teoria/6.2-ej-set&map.pdf, página 19 (desarrollo: páginas 20-21).
 *
 * Implementar una función:
 *
 * bool en_todos(vector<set<int>>& V);
 *
 * que devuelva true si existe al menos un elemento que pertenece a todos
 * los conjuntos V[j], y false en caso contrario.
 *
 * Ejemplo 1:
 * V[0] = {0,2,3,4,5}
 * V[1] = {0,1,5,7}
 * V[2] = {2,3,5,6,7}
 * Devuelve true: el 5 está en todos los conjuntos.
 *
 * Ejemplo 2:
 * V[0] = {0,2,3,4,5}
 * V[1] = {0,1,7}
 * V[2] = {2,3,5,6,7}
 * Devuelve false.
 */

#include <iostream>
#include <set>
#include <vector>

using namespace std;

bool en_todos(vector<set<int>>& V){
    if(V.empty()) return false;

    const set<int>& s = V[0];

    for( const int x : s){
        bool tieneTodas = true;
        for( const set<int>& ss : V ){
            if( !ss.contains(x) ) tieneTodas = false;
        }
        if( tieneTodas == true){
            return true;
        }
    }
    return false;
};

int main() {
    vector<set<int>> con_comun{{0, 2, 3, 4, 5}, {0, 1, 5, 7}, {2, 3, 5, 6, 7}};
    if (!en_todos(con_comun)) {
        cerr << "Falló el primer ejemplo. El 5 está en todos los conjuntos.\n";
        return 1;
    }

    vector<set<int>> sin_comun{{0, 2, 3, 4, 5}, {0, 1, 7}, {2, 3, 5, 6, 7}};
    if (en_todos(sin_comun)) {
        cerr << "Falló el segundo ejemplo. La intersección debe ser vacía.\n";
        return 1;
    }

    vector<set<int>> con_vacio{{1}, {}, {1, 2}};
    if (en_todos(con_vacio)) {
        cerr << "Falló la prueba con un conjunto vacío. Ningún elemento puede estar en todos.\n";
        return 1;
    }

    cout << "Pruebas superadas.\n";
    return 0;
}
