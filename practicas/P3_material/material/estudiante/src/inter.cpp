/**
 * @file inter.cpp
 * @brief Calcula la intersección de dos guías telefónicas.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para implementar la lectura de las dos guías y
 *       verificar los contactos comunes con los archivos de ejemplo.
 */

#include "guiatlf.h"

#include <fstream>
#include <iostream>

/**
 * @brief Muestra la intersección de dos guías telefónicas.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Rutas de la primera y de la segunda guía.
 * @return 0 si se completó la operación, o 1 si hubo un error.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <guía1> <guía2>\n";
        return 1;
    }

    Guia_Tlf primera;
    std::ifstream entrada1(argv[1]);
    if (!(entrada1 >> primera)) {
        std::cerr << "No se pudo leer la guía " << argv[1] << '\n';
        return 1;
    }

    Guia_Tlf segunda;
    std::ifstream entrada2(argv[2]);
    if (!(entrada2 >> segunda)) {
        std::cerr << "No se pudo leer la guía " << argv[2] << '\n';
        return 1;
    }

    Guia_Tlf resultado = primera.inter(segunda);
    std::cout << resultado;
    return 0;
}
