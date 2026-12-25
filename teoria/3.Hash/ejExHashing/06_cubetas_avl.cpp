/*
Ejercicio 6. Tabla hash con cubetas AVL
Fuente. 3.ejercicios-hashing.pdf, página 48.

Distribuye las claves usando h(k) = k mod M. Cada cubeta es un AVL que
recibe sus claves en orden de llegada. Devuelve el preorden de cada AVL,
con un vector vacío para una cubeta sin claves. La prueba usa 126, tal como
figura en la fila de claves del PDF. El dibujo de la tabla lo rotula 826.
*/

#include <cstddef>
#include <iostream>
#include <vector>

std::vector<std::vector<int>> cubetas_avl(const std::vector<int>& claves, int M);

int main() {
    const std::vector<int> claves{16, 72, 126, 1016, 12, 42, 623, 22, 32};
    const auto cubetas = cubetas_avl(claves, 10);
    const std::vector<std::vector<int>> esperadas{
        {}, {}, {42, 22, 12, 32, 72}, {623}, {}, {}, {126, 16, 1016}, {}, {}, {}
    };

    // Salida esperada (las demás cubetas están vacías)
    // 2: 42 22 12 32 72
    // 3: 623
    // 6: 126 16 1016
    for (std::size_t i = 0; i < cubetas.size(); ++i) {
        if (cubetas[i].empty()) {
            continue;
        }
        std::cout << i << ':';
        for (int clave : cubetas[i]) {
            std::cout << ' ' << clave;
        }
        std::cout << '\n';
    }
    return cubetas == esperadas ? 0 : 1;
}
