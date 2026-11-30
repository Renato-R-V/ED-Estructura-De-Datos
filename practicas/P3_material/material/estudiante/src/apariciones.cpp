/**
 * @file apariciones.cpp
 * @brief Cuenta las apariciones de un carácter en un diccionario.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para implementar la lectura de argumentos y comparar
 *       el recuento de caracteres con el diccionario de ejemplo.
 */

#include "dictionary.h"

#include <fstream>
#include <iostream>
#include <string>

/**
 * @brief Muestra el número de apariciones del carácter indicado.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Ruta del diccionario y carácter que se busca.
 * @return 0 si se completó la operación, o 1 si hubo un error.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <diccionario> <carácter>\n";
        return 1;
    }

    const std::string caracter(argv[2]);
    if (caracter.size() != 1) {
        std::cerr << "Indica un solo carácter de un byte.\n";
        return 1;
    }

    Dictionary diccionario;
    std::ifstream entrada(argv[1]);
    if (!(entrada >> diccionario)) {
        std::cerr << "No se pudo leer el diccionario " << argv[1] << '\n';
        return 1;
    }

    std::cout << diccionario.getOccurrences(caracter[0]) << '\n';
    return 0;
}
