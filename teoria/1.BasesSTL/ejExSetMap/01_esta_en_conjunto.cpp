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
#include <iostream>

using namespace std;

void esta_en_conjunto(vector<set<int>>& v, map< int, list<int >>& recuento){

    int i = 0;
    for(const auto& xset : v){
        for( const int x : xset){
            recuento[x].push_back(i);
        }
        i++;
    }
}

int main() {

    vector<set<int>> v = {{1,20,3}, {20,3,45}, {3,45,5,93}, {20,45,6,8}, {93}, {1,3,5}};
    map<int, list<int>> recuento;
    const map<int, list<int>> esperado = {
        {1,  {0, 5}},
        {3,  {0, 1, 2, 5}},
        {5,  {2, 5}},
        {6,  {3}},
        {8,  {3}},
        {20, {0, 1, 3}},
        {45, {1, 2, 3}},
        {93, {2, 4}}
    };

    esta_en_conjunto(v, recuento);

    // Los conjuntos vacíos cuentan para el índice aunque no aporten claves.
    vector<set<int>> con_huecos{{}, {-2}, {}, {-2, 0}};
    map<int, list<int>> recuento_con_huecos;
    const map<int, list<int>> esperado_con_huecos{{-2, {1, 3}}, {0, {3}}};
    esta_en_conjunto(con_huecos, recuento_con_huecos);

    const bool ejemplo_correcto = recuento == esperado;
    const bool huecos_correctos = recuento_con_huecos == esperado_con_huecos;
    if (!ejemplo_correcto) {
        cerr << "El recuento del ejemplo difiere del mapa esperado.\n";
    }
    if (!huecos_correctos) {
        cerr << "Con conjuntos vacíos, se esperaba -2 en {1, 3} y 0 en {3}.\n";
    }

    if (ejemplo_correcto && huecos_correctos) {
        cout << "Pruebas superadas.\n";
        return 0;
    }
    return 1;
}
