/*
Ejercicio 7. Hashing doble con tabla de tamaño 11
Fuente. 3.ejercicios-hashing.pdf, páginas 49–50.

Inserta las claves no negativas en una tabla hash cerrada usando
h(k) = k mod 11 y el salto 7 - (k mod 7). Devuelve la tabla final
(-1 representa una casilla vacía) y el salto y las posiciones probadas
para cada clave en orden de llegada, incluida la posición inicial.
La fórmula da un salto de 1 para 20 aunque la fila de la página 49 indica 4.
*/

#include <cstddef>
#include <iostream>
#include <vector>

struct ResultadoSondeo {
    std::vector<int> tabla;
    std::vector<int> saltos;
    std::vector<std::vector<int>> posiciones;
};

ResultadoSondeo hashing_doble_11(const std::vector<int>& claves);

int main() {
    const std::vector<int> claves{12, 41, 8, 34, 51, 20, 43, 39};
    const ResultadoSondeo resultado = hashing_doble_11(claves);
    const std::vector<int> tabla_esperada{-1, 12, 34, 8, -1, -1, 39, 51, 41, 20, 43};
    const std::vector<int> saltos_esperados{2, 1, 6, 1, 5, 1, 6, 3};
    const std::vector<std::vector<int>> posiciones_esperadas{
        {1}, {8}, {8, 3}, {1, 2}, {7}, {9}, {10}, {6}
    };

    // Salida esperada (-1 representa una casilla vacía)
    // Tabla: -1 12 34 8 -1 -1 39 51 41 20 43
    // Saltos: 2 1 6 1 5 1 6 3
    // Sondas: 10
    std::cout << "Tabla:";
    for (int clave : resultado.tabla) {
        std::cout << ' ' << clave;
    }
    std::cout << "\nSaltos:";
    for (int salto : resultado.saltos) {
        std::cout << ' ' << salto;
    }
    std::size_t sondas = 0;
    for (const auto& posiciones : resultado.posiciones) {
        sondas += posiciones.size();
    }
    std::cout << "\nSondas: " << sondas << '\n';
    return resultado.tabla == tabla_esperada && resultado.saltos == saltos_esperados &&
           resultado.posiciones == posiciones_esperadas ? 0 : 1;
}
