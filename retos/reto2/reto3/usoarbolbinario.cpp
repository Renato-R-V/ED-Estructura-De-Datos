/**
 * @file usoarbolbinario.cpp
 * @brief Comprime y expande ficheros de árboles binarios.
 * @author Renato Ramirez Vida
 */

#include "serializacion.h"

#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <comprimir|expandir> <entrada> <salida>\n";
        return 1;
    }

    const std::string modo(argv[1]);
    if (modo != "comprimir" && modo != "expandir") {
        std::cerr << "El modo debe ser comprimir o expandir.\n";
        return 1;
    }

    std::ifstream entrada(argv[2], std::ios::binary);
    bintree<std::string> arbol;
    if (!(entrada >> arbol)) {
        std::cerr << "No se pudo leer un árbol válido en " << argv[2] << '\n';
        return 1;
    }

    std::ofstream salida(argv[3], std::ios::binary);
    if (modo == "comprimir")
        salida << arbol;
    else
        escribir_preorden_clasico(salida, arbol);

    salida.close();
    if (!salida) {
        std::cerr << "No se pudo escribir el árbol en " << argv[3] << '\n';
        return 1;
    }
    return 0;
}
