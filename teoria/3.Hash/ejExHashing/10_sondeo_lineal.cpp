/*
Redispersión lineal
Fuente: 3.ejercicios-hashing.pdf, página 59.

Dado un vector que indica qué casillas de una tabla están ocupadas y un
índice inicial, devuelve las sondas en orden hasta el primer hueco,
incluyéndolo. Si se agota la tabla, devuelve las casillas visitadas.
En el ejemplo, las casillas 2 a 6 están ocupadas y la búsqueda empieza en 2.
*/

#include <iostream>
#include <vector>

std::vector<int> sondeo_lineal(const std::vector<bool>& ocupadas, int inicial);

int main() {
    const std::vector<bool> ocupadas{false, false, true, true, true, true, true, false, false, false};
    const auto sondas = sondeo_lineal(ocupadas, 2);

    // Salida esperada: Sondas: 2 3 4 5 6 7
    std::cout << "Sondas:";
    for (int casilla : sondas) {
        std::cout << ' ' << casilla;
    }
    std::cout << '\n';
    return sondas == std::vector<int>{2, 3, 4, 5, 6, 7} ? 0 : 1;
}
