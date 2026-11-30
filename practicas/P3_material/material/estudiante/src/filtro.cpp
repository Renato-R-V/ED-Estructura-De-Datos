/**
 * @file filtro.cpp
 * @brief Filtra los contactos de una guía por prefijo.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para implementar la lectura de la guía y comprobar
 *       que el filtro selecciona los contactos con el prefijo indicado.
 */

#include "guiatlf.h"

#include <fstream>
#include <iostream>

/**
 * @brief Muestra los contactos cuyo nombre comienza por el prefijo indicado.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Ruta de la guía y prefijo de los nombres.
 * @return 0 si se completó la operación, o 1 si hubo un error.
 */
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Uso: " << argv[0] << " <guía> <prefijo>\n";
        return 1;
    }

    Guia_Tlf guia;
    std::ifstream entrada(argv[1]);
    if (!(entrada >> guia)) {
        std::cerr << "No se pudo leer la guía " << argv[1] << '\n';
        return 1;
    }

    Guia_Tlf resultado = guia.filtro(argv[2]);
    std::cout << resultado;
    return 0;
}
