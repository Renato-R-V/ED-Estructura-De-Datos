/*
Ejercicio 1. Matriz de enteros con iteración por columnas
Fuente: ej-iter.pdf, páginas 4–17.

La matriz almacena sus elementos por filas en un array plano. Implementa
un iterador que recorra las columnas de izquierda a derecha y cada columna
de arriba abajo, devolviendo solo los valores pares. Implementa el avance,
la desreferencia, la comparación y los métodos begin() y end() de Matriz.
*/

#include <iostream>
#include <vector>

class Matriz {
    int* datos;
    int nf;
    int nc;

public:
    Matriz(int filas, int columnas, const int* valores);
    ~Matriz();

    Matriz(const Matriz&) = delete;
    Matriz& operator=(const Matriz&) = delete;

    class iterator {
        int* m_datos;
        int nf, nc;
        int fila, col;

    public:
        iterator(int* datos = nullptr, int filas = 0, int columnas = 0,
                 int fila_actual = 0, int columna_actual = 0);
        int operator*() const;
        iterator& operator++();
        bool operator!=(const iterator& otro) const;
    };

    iterator begin();
    iterator end();
};

int main() {
    const int valores[] = {
        5, 4, 3,
        2, 1, 2,
        9, 0, 2,
        8, 9, 1,
    };
    Matriz matriz(4, 3, valores);
    const std::vector<int> esperados{2, 8, 4, 0, 2, 2};
    std::vector<int> obtenidos;

    // Salida esperada al ejecutar.
    // Pares por columnas: 2 8 4 0 2 2
    std::cout << "Pares por columnas:";
    const auto fin = matriz.end();
    for (auto it = matriz.begin(); it != fin && obtenidos.size() <= esperados.size(); ++it) {
        obtenidos.push_back(*it);
        std::cout << ' ' << obtenidos.back();
    }
    std::cout << '\n';

    // Si todos son impares, begin() representa el final del recorrido.
    const int impares[] = {5, 3, 9, 1};
    Matriz sin_pares(2, 2, impares);
    return obtenidos == esperados && !(sin_pares.begin() != sin_pares.end()) ? 0 : 1;
}
