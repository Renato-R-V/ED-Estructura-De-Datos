/*
Tamaño de tabla y distribución de una secuencia
Fuente: 3.ejercicios-hashing.pdf, página 73.

Dados los múltiplos de 4 del ejemplo, devuelve para cada clave su
índice inicial clave mod tamaño. Compara tablas de tamaño 8 y 7.
Utiliza las siete claves de la tabla de la diapositiva, en su orden.
*/

#include <iostream>
#include <vector>

std::vector<int> indices_iniciales(const std::vector<int>& claves, int capacidad);

int main() {
    const std::vector<int> claves{4, 8, 12, 16, 20, 24, 28};
    const auto compuesta = indices_iniciales(claves, 8);
    const auto prima = indices_iniciales(claves, 7);

    // Salida esperada al ejecutar.
    // Tamaño 8: 4 0 4 0 4 0 4
    // Tamaño 7: 4 1 5 2 6 3 0
    const auto mostrar = [](const char* titulo, const std::vector<int>& indices) {
        std::cout << titulo;
        for (int indice : indices) {
            std::cout << ' ' << indice;
        }
        std::cout << '\n';
    };
    mostrar("Tamaño 8:", compuesta);
    mostrar("Tamaño 7:", prima);

    const bool correcto = compuesta == std::vector<int>{4, 0, 4, 0, 4, 0, 4}
                       && prima == std::vector<int>{4, 1, 5, 2, 6, 3, 0};
    return correcto ? 0 : 1;
}
