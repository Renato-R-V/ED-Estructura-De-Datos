/**
 * @file modificar.cpp
 * @brief Modifica el teléfono de un contacto.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para conectar la lectura de la guía con el método
 *       de modificación y probar nombres con espacios.
 */

#include "guiatlf.h"

#include <fstream>
#include <iostream>

/**
 * @brief Muestra la guía con el nuevo teléfono del contacto indicado.
 * @param argc Número de argumentos, incluido el nombre del programa.
 * @param argv Ruta de la guía, nombre completo y nuevo teléfono.
 * @return 0 si se completó la operación, o 1 si hubo un error.
 */
int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <guía> <nombre> <teléfono nuevo>\n";
        return 1;
    }

    Guia_Tlf guia;
    std::ifstream entrada(argv[1]);
    if (!(entrada >> guia)) {
        std::cerr << "No se pudo leer la guía " << argv[1] << '\n';
        return 1;
    }

    if (guia.contabiliza(argv[2]) == 0) {
        std::cerr << "No hay ningún contacto con el nombre " << argv[2] << '\n';
        return 1;
    }

    guia.modi(argv[2], argv[3]);
    std::cout << guia;
    return 0;
}
