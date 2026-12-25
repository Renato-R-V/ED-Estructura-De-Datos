/*
Ejercicio 4. Matriz sesgada con un iterador de pares
Fuente: ej-iter.pdf, páginas 28–32.

Representa una matriz cuadrada como un vector de listas de enteros.
Implementa el acceso a la etiqueta de una celda mediante
operator()(fila, columna), como en el ejemplo de la página 32.
Implementa una clase iteradora que recorra por filas únicamente los
valores pares y los métodos begin() y end() de la matriz.
*/

#include <cstddef>
#include <iostream>
#include <list>
#include <vector>

class matriz_sesgada {
    using Filas = std::vector<std::list<int>>;
    Filas datos;

public:
    template <std::size_t N>
    explicit matriz_sesgada(const int (&valores)[N][N]);

    int& operator()(int fila, int columna);

    class iterator {
        Filas::iterator fila, final;
        std::list<int>::iterator columna;
        friend class matriz_sesgada;

    public:
        int& operator*();
        iterator& operator++();
        bool operator==(const iterator& otro) const;
        bool operator!=(const iterator& otro) const;
    };

    iterator begin();
    iterator end();
};

int main() {
    const int valores[6][6] = {
        {7, 9, 4, 6, 1, 3},
        {5, 9, 3, 7, 1, 5},
        {1, 3, 7, 3, 3, 1},
        {5, 5, 5, 5, 5, 5},
        {3, 1, 1, 2, 9, 9},
        {1, 5, 1, 3, 7, 7},
    };
    matriz_sesgada matriz(valores);

    // Salida esperada al ejecutar.
    // Matriz:
    // 7 9 4 6 1 3
    // 5 9 3 7 1 5
    // 1 3 7 3 3 1
    // 5 5 5 5 5 5
    // 3 1 1 2 9 9
    // 1 5 1 3 7 7
    // Pares por filas: 4 6 2
    bool acceso_correcto = true;
    std::cout << "Matriz:\n";
    for (int fila = 0; fila < 6; ++fila) {
        for (int columna = 0; columna < 6; ++columna) {
            const int valor = matriz(fila, columna);
            acceso_correcto = acceso_correcto && valor == valores[fila][columna];
            if (columna != 0) {
                std::cout << ' ';
            }
            std::cout << valor;
        }
        std::cout << '\n';
    }

    const std::vector<int> esperados{4, 6, 2};
    std::vector<int> obtenidos;
    std::cout << "Pares por filas:";
    auto it = matriz.begin();
    const auto fin = matriz.end();
    for (; it != fin && obtenidos.size() <= esperados.size(); ++it) {
        obtenidos.push_back(*it);
        std::cout << ' ' << obtenidos.back();
    }
    std::cout << '\n';

    return acceso_correcto && obtenidos == esperados && it == fin ? 0 : 1;
}
