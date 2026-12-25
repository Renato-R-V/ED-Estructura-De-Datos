/*
Índice de páginas y palabras con listas múltiples
Fuente: 3.ejercicios-hashing.pdf, páginas 62–68, ejemplos en 64 y 67.

Representa la relación entre páginas y palabras mediante listas múltiples.
Cada relación debe poder recorrerse tanto por palabra como por página.
Implementa el registro de una asociación y las consultas en ambos sentidos.
*/

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

class IndicePaginasPalabras {
    // Declara aquí la representación de las listas múltiples.
public:
    void agregar(int pagina, const std::string& palabra);
    std::vector<int> paginas_de(const std::string& palabra) const;
    std::vector<std::string> palabras_de(int pagina) const;
};

int main() {
    IndicePaginasPalabras indice;
    indice.agregar(1, "algo");
    indice.agregar(1, "donde");
    indice.agregar(1, "mal");
    indice.agregar(2, "donde");
    indice.agregar(2, "pato");
    indice.agregar(3, "algo");
    indice.agregar(3, "pato");

    const std::vector<std::vector<std::string>> palabras_esperadas{
        {"algo", "donde", "mal"}, {"donde", "pato"}, {"algo", "pato"}
    };
    const std::vector<std::string> palabras{"algo", "donde", "mal", "pato"};
    const std::vector<std::vector<int>> paginas_esperadas{{1, 3}, {1, 2}, {1}, {2, 3}};
    bool correcto = true;

    // Salida esperada al ejecutar (se ordena solo para mostrar y verificar).
    // Página 1: algo donde mal
    // Página 2: donde pato
    // Página 3: algo pato
    // algo: 1 3
    // donde: 1 2
    // mal: 1
    // pato: 2 3
    for (std::size_t i = 0; i < palabras_esperadas.size(); ++i) {
        const int pagina = static_cast<int>(i) + 1;
        auto obtenidas = indice.palabras_de(pagina);
        std::sort(obtenidas.begin(), obtenidas.end());
        std::cout << "Página " << pagina << ':';
        for (const auto& palabra : obtenidas) {
            std::cout << ' ' << palabra;
        }
        std::cout << '\n';
        if (obtenidas != palabras_esperadas[i]) {
            correcto = false;
        }
    }
    for (std::size_t i = 0; i < palabras.size(); ++i) {
        auto obtenidas = indice.paginas_de(palabras[i]);
        std::sort(obtenidas.begin(), obtenidas.end());
        std::cout << palabras[i] << ':';
        for (int pagina : obtenidas) {
            std::cout << ' ' << pagina;
        }
        std::cout << '\n';
        if (obtenidas != paginas_esperadas[i]) {
            correcto = false;
        }
    }
    return correcto ? 0 : 1;
}
