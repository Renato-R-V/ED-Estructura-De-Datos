/*
Método del centro del cuadrado
Fuente: 3.ejercicios-hashing.pdf, página 57.

Calcula el índice de una clave entera no negativa mediante el centro del
cuadrado. La diapositiva usa h(x) = floor(x*x / C) mod B, con divisor C y
tamaño de tabla B positivos. Para el ejemplo, x = 456, C = 354 y B = 8.
*/

#include <iostream>

int hash_centro_cuadrado(int clave, int divisor, int capacidad);

int main() {
    const int indice = hash_centro_cuadrado(456, 354, 8);

    // Salida esperada: Índice: 3
    std::cout << "Índice: " << indice << '\n';
    return indice == 3 ? 0 : 1;
}
