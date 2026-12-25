/*
Ejercicio 8. Hashing doble con tabla de tamaño 7
Fuente. 3.ejercicios-hashing.pdf, páginas 51–52.

Inserta las claves no negativas en orden. Usa como posición inicial
k mod 7 y como salto 1 + (k mod 5). Devuelve la tabla final (-1 significa
vacío) y las posiciones visitadas por cada clave, incluida la inicial.
*/

#include <cstddef>
#include <iostream>
#include <vector>

struct ResultadoSondeo {
    std::vector<int> tabla;
    std::vector<std::vector<int>> posiciones;
};

ResultadoSondeo hashing_doble_7(const std::vector<int>& claves);

int main() {
    const std::vector<int> claves{3, 10, 29, 66, 127};
    const ResultadoSondeo resultado = hashing_doble_7(claves);
    const std::vector<int> tabla_esperada{127, 29, -1, 3, 10, 66, -1};
    const std::vector<std::vector<int>> posiciones_esperadas{
        {3}, {3, 4}, {1}, {3, 5}, {1, 4, 0}
    };

    // Salida esperada (-1 representa una casilla vacía)
    // Tabla: 127 29 -1 3 10 66 -1
    // 3: 3
    // 10: 3 4
    // 29: 1
    // 66: 3 5
    // 127: 1 4 0
    std::cout << "Tabla:";
    for (int clave : resultado.tabla) {
        std::cout << ' ' << clave;
    }
    std::cout << '\n';
    if (resultado.posiciones.size() != claves.size()) {
        return 1;
    }
    for (std::size_t i = 0; i < claves.size(); ++i) {
        std::cout << claves[i] << ':';
        for (int posicion : resultado.posiciones[i]) {
            std::cout << ' ' << posicion;
        }
        std::cout << '\n';
    }
    return resultado.tabla == tabla_esperada && resultado.posiciones == posiciones_esperadas ? 0 : 1;
}
