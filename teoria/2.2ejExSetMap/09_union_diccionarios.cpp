/**
 * EJERCICIO 9. Fusión (unión) de diccionarios
 * Fuente: teoria/6.2-ej-set&map.pdf, página 29 (desarrollo: páginas 30-31).
 *
 * Dados dos maps, M1 y M2, definidos como:
 *
 * map<string, int> M1, M2;
 *
 * con el primer campo representando el nombre de una persona (string)
 * y el segundo campo su número de seguidores (int) en una red social,
 * implementar una función:
 *
 * map<string, int> Union(map<string, int>& M1, map<string, int>& M2);
 *
 * que obtenga el map correspondiente a la unión de los dos maps de
 * entrada. Si la misma persona aparece en M1 y M2, el número de seguidores
 * del resultado será la suma de sus seguidores en ambos mapas. Si solo
 * aparece en uno de los dos, su valor se mantiene en el map resultado.
 *
 * Ejemplo de la diapositiva:
 * M1 = {"Juan" -> 100, "Maria" -> 200, "Pedro" -> 10}
 * M2 = {"Juan" -> 50, "Luis" -> 30, "Maria" -> 100}
 * Resultado = {"Juan" -> 150, "Luis" -> 30, "Maria" -> 300, "Pedro" -> 10}.
 *
 * Las claves string están ordenadas en los maps.
 */

#include <map>
#include <string>

using namespace std;

int main() {
}
