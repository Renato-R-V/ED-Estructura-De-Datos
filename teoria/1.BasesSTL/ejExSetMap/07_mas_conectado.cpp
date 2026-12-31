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

#include <iostream>
#include <algorithm>
#include <iterator>
#include <set>
#include <vector>

using namespace std;

int mas_conectado(vector<set<int>>& VS){
    if( VS.empty()) return -1;

    int n_coinc_max = 0;
    int index_max = 0;

    for( int i = 0; i < VS.size(); i++){

        set<int> s1 = VS[i];
        int coincidencias = -1; // se va a contar a si misma
        
        for( const set<int>& s2 : VS){
            set<int> aux;
            set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(), inserter(aux, aux.begin()));
            if(!aux.empty()){
                coincidencias++;
            }
        }


        if(n_coinc_max < coincidencias){
            n_coinc_max = coincidencias;
            index_max = i;
        }
    }
    return index_max;
};

int main() {
    struct Caso {
        vector<set<int>> conjuntos;
        int esperado;
    };

    vector<Caso> casos{
        {{{0}, {1}, {2}, {0, 1, 2}}, 3},
        {{{0, 1, 2}, {0}, {1}, {2}}, 0},
        {{{0, 6, 9}, {5, 6, 9}, {5}, {1}, {5, 9}, {5}, {1, 5, 7}}, 1},
        {{{0}, {1}, {2}}, 0}  // Todos empatan con cero conexiones.
    };

    bool correcto = true;
    int numero = 1;
    for (auto& caso : casos) {
        const int resultado = mas_conectado(caso.conjuntos);
        cout << "Caso " << numero++ << ": " << resultado
             << " (esperado " << caso.esperado << ")\n";
        correcto = correcto && resultado == caso.esperado;
    }
    return correcto ? 0 : 1;
}
