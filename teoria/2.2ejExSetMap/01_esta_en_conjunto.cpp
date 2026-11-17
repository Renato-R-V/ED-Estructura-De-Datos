/**
 * EJERCICIO 1. Mapeo de frecuencias y posiciones
 * Fuente: teoria/6.2-ej-set&map.pdf, página 2 (desarrollo: páginas 3-5).
 *
 * Dado un vector de conjuntos vector<set<int>> V, implementa una función:
 *
 * void esta_en_conjunto(vector<set<int>>& v,
 *                       map<int, list<int>>& recuento);
 *
 * que devuelva, a través del map recuento, cada uno de los elementos que
 * aparecen en algún conjunto y una lista de las posiciones del vector en
 * las que se puede encontrar. Las posiciones se numeran a partir de 0.
 *
 * Por ejemplo, si:
 * v = [{1,20,3}, {20,3,45}, {3,45,5,93}, {20,45,6,8}, {93}, {1,3,5}]
 *
 * entonces debe devolver:
 * recuento = {
 *     1  -> {0,5},

 *     3  -> {0,1,2,5},
 *     5  -> {2,5},
 *     6  -> {3},
 *     8  -> {3},
 *     20 -> {0,1,3},
 *     45 -> {1,2,3},
 *     93 -> {2,4}
 * }
 *
 * Las claves quedan ordenadas en el map.
 */
#include <list>
#include <map>
#include <set>
#include <vector>

using namespace std;

void esta_en_conjunto(vector<set<int>>& v, map< int, list<int >>& recuento){
    recuento.clear();
    for ( size_t i=0; i < v.size() ; ++i){
        // v[i] es un set 
            // -> i indica la posicion en el vector
            // -> i NO indica el valor de una llave
        recuento[i] = 
    }
}

int main() {

    vector<set<int>> v = {{1,20,3}, {20,3,45}, {3,45,5,93}, {20,45,6,8}, {93}, {1,3,5}};

    esta_en_conjunto( v, mi_map);
}
