/**
 * EJERCICIO 10. Suma constante (el árbol recursivo)
 * Fuente: teoria/6.2-ej-set&map.pdf, página 32 (desarrollo: páginas 33-35).
 *
 * Implementar una función:
 *
 * bool tiene_suma_constante(set<int>& s, int M);
 *
 * que, dado un conjunto de enteros s y un entero M, devuelva true si
 * existe un subconjunto de elementos de s cuyos valores sumen exactamente
 * M, y false en caso contrario.
 *
 * Por ejemplo, si s = {1,2,3,4,5,6}:
 * tiene_suma_constante(s, 15) devuelve true.
 * tiene_suma_constante(s, 22) devuelve false.
 *
 * Se admite el subconjunto vacío, cuya suma es 0, como muestra la página
 * 33. El enunciado no limita los enteros a valores positivos.
 */

#include <iostream>
#include <set>

using namespace std;

bool tiene_suma_constante(set<int>& s, int M){
    if ( s.empty()) return false;
    for( auto it1 = s.begin(); it1 != s.end() ; ++it1){
        for( auto it2 = s.begin(); it2 != s.end() ; ++it2){
            if(it1 == it2) continue;
            if(M-*it1 == 0){
                return true;
            }
            set<int> aux(s);
            if(tiene_suma_constante(aux, M-*it1)){
                return true;
            }
        }
    }
    return false;
};

int main() {
    struct Caso {
        set<int> elementos;
        int objetivo;
        bool esperado;
    };

    Caso casos[] = {
        {{1, 2, 3, 4, 5, 6}, 15, true},
        {{1, 2, 3, 4, 5, 6}, 22, false},
        {{-4, 2, 7}, -2, true},
        {{2, 5}, 4, false},
        {{}, 0, true},
        {{}, 1, false}
    };

    for (auto& caso : casos) {
        const bool resultado = tiene_suma_constante(caso.elementos, caso.objetivo);
        if (resultado != caso.esperado) {
            cerr << boolalpha << "Falló la prueba para M = " << caso.objetivo
                 << ". Se esperaba " << caso.esperado << " y se obtuvo " << resultado << ".\n";
            return 1;
        }
    }

    cout << "Pruebas superadas.\n";
    return 0;
}


// Solucion - No iterativa

bool tiene_suma_constante(const set<int>& s, int M) {
    set<int> sumas_posibles{0};

    for (int x : s) {
        set<int> nuevas_sumas = sumas_posibles;

        for (int suma : sumas_posibles) {
            nuevas_sumas.insert(suma + x);
        }

        sumas_posibles.swap(nuevas_sumas);
    }

    return sumas_posibles.count(M) != 0;
}