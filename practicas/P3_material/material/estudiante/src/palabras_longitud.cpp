/**
 * @file palabras_longitud.cpp
 * @brief Selecciona palabras de una longitud dada.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para implementar la lectura de argumentos y verificar
 *       el filtro de palabras con el diccionario de ejemplo.
 */

#include "dictionary.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

/**
 * @brief Muestra las palabras de la longitud indicada.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Ruta del diccionario y longitud solicitada.
 * @return 0 si se completó la operación, o 1 si hubo un error.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <diccionario> <longitud>\n";
        return 1;
    }

    std::istringstream argumento(argv[2]);
    int longitud;
    if (!(argumento >> longitud) || !argumento.eof() || longitud < 0) {
        std::cerr << "La longitud debe ser un entero no negativo.\n";
        return 1;
    }

    Dictionary diccionario;
    std::ifstream entrada(argv[1]);
    if (!(entrada >> diccionario)) {
        std::cerr << "No se pudo leer el diccionario " << argv[1] << '\n';
        return 1;
    }

    for (const std::string& palabra : diccionario.wordsOfLength(longitud))
        std::cout << palabra << '\n';

    return 0;
}
