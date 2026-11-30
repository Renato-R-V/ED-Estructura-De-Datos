/**
 * @file union.cpp
 * @brief Calcula la unión de dos diccionarios de palabras.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para implementar la lectura de los dos diccionarios
 *       y verificar que su unión contiene cada palabra una sola vez.
 */

#include "dictionary.h"

#include <fstream>
#include <iostream>

/**
 * @brief Muestra la unión de dos diccionarios.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Rutas de los dos diccionarios de palabras.
 * @return 0 si se completó la operación, o 1 si hubo un error.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <diccionario1> <diccionario2>\n";
        return 1;
    }

    Dictionary primero;
    std::ifstream entrada1(argv[1]);
    if (!(entrada1 >> primero)) {
        std::cerr << "No se pudo leer el diccionario " << argv[1] << '\n';
        return 1;
    }

    Dictionary segundo;
    std::ifstream entrada2(argv[2]);
    if (!(entrada2 >> segundo)) {
        std::cerr << "No se pudo leer el diccionario " << argv[2] << '\n';
        return 1;
    }

    primero.anade(segundo);
    std::cout << primero;
    return 0;
}
