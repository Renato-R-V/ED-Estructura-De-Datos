/**
 * EJERCICIO 2. Subconjuntos propios consecutivos
 * Fuente: teoria/6.2-ej-set&map.pdf, página 6 (desarrollo: páginas 7-9).
 *
 * Dado un vector de conjuntos vector<set<int>> L, implementar una función:
 *
 * bool subconjunto_propio(vector<set<int>>& L);
 *
 * que devuelva true si los conjuntos del vector L son subconjuntos propios
 * en forma consecutiva. Es decir, si L = (A0, A1, ..., An-1), debe ocurrir
 * que Aj sea un subconjunto propio de Aj+1 para j = 0, ..., n-2.
 *
 * A es subconjunto propio de B cuando todos los elementos de A pertenecen
 * a B y, además, A != B.
 *
 * Ejemplos:
 * L = [{1,2,3}, {1,2,3,4}, {1,2,3,4,6}] devuelve true.
 * L = [{1,2,3}, {1,2,3,4}, {1,3,4,6}]   devuelve false.
 */

#include <iostream>
#include <set>
#include <vector>

using namespace std;

bool setA_contenido_en_SetB( set<int> setA , set<int> setB){

    if(setA.size()>= setB.size()) return false;

    bool contenido = true;
    for( const int x : setA){
        if(!setB.contains(x) ) contenido = false;
    }
    return contenido;
};
bool subconjunto_propio(vector<set<int>>& L){
    if( L.empty() ) return false;

    bool essubconj_propio = true;

    auto s1 = L[0];
    for(int i=0; i < L.size(); i++ ){
        auto s2 = L[i];
        if(setA_contenido_en_SetB(s1, s2) == false){
            essubconj_propio = false;
            break;
        }
        s1 = L[i];
    }
    return essubconj_propio;
};

int main() {
    vector<set<int>> creciente{{1, 2, 3}, {1, 2, 3, 4}, {1, 2, 3, 4, 6}};
    vector<set<int>> falta_elemento{{1, 2, 3}, {1, 2, 3, 4}, {1, 3, 4, 6}};
    vector<set<int>> iguales{{1, 2}, {1, 2}};
    vector<set<int>> mayor_sin_contener{{1, 2}, {1, 3, 4}};

    const bool caso_creciente = subconjunto_propio(creciente);
    const bool caso_falta_elemento = subconjunto_propio(falta_elemento);
    const bool caso_iguales = subconjunto_propio(iguales);
    const bool caso_mayor = subconjunto_propio(mayor_sin_contener);

    cout << boolalpha
         << "Cadena creciente = " << caso_creciente << " (esperado: true)\n"
         << "Falta un elemento = " << caso_falta_elemento << " (esperado: false)\n"
         << "Conjuntos iguales = " << caso_iguales << " (esperado: false)\n"
         << "Mayor sin contener = " << caso_mayor << " (esperado: false)\n";

    return caso_creciente && !caso_falta_elemento && !caso_iguales && !caso_mayor ? 0 : 1;
}
