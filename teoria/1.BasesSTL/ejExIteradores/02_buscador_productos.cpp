/*
Ejercicio 2. Buscador de productos por código
Fuente: ej-iter.pdf, páginas 19–22.

Representa el buscador con un mapa que asocie cada código de producto al
conjunto de comercios que lo venden. Implementa la inserción de productos,
la consulta de sus comercios mediante operator[] y una clase iteradora
que recorra todos los productos. Si el código consultado no existe,
devuelve un conjunto vacío. Implementa también begin() y end().
*/

#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

class buscador {
    using Productos = std::map<int, std::set<std::string>>;
    Productos productos;

public:
    void Insertar(const int& codigo, const std::set<std::string>& comercios);
    std::set<std::string> operator[](const int& codigo);

    class iterator {
        Productos::iterator it;
        friend class buscador;

    public:
        const Productos::value_type& operator*() const;
        iterator& operator++();
        bool operator==(const iterator& otro) const;
        bool operator!=(const iterator& otro) const;
    };

    iterator begin();
    iterator end();
};

int main() {
    buscador productos;
    productos.Insertar(101, {"Tienda A", "Tienda B"});
    productos.Insertar(102, {"Tienda C"});

    const std::set<std::string> comercios = productos[101];
    const bool desconocido_sin_comercios = productos[999].empty();
    using Producto = std::pair<int, std::set<std::string>>;
    const std::vector<Producto> esperados{
        {101, {"Tienda A", "Tienda B"}},
        {102, {"Tienda C"}},
    };
    std::vector<Producto> obtenidos;

    // Salida esperada al ejecutar.
    // Consulta 101: Tienda A, Tienda B
    // Consulta 999 vacía: true
    // Producto 101: Tienda A, Tienda B
    // Producto 102: Tienda C
    const auto imprimir_comercios = [](const std::set<std::string>& tiendas) {
        const char* separador = " ";
        for (const auto& tienda : tiendas) {
            std::cout << separador << tienda;
            separador = ", ";
        }
        std::cout << '\n';
    };
    std::cout << "Consulta 101:";
    imprimir_comercios(comercios);
    std::cout << "Consulta 999 vacía: " << std::boolalpha << desconocido_sin_comercios << '\n';

    auto it = productos.begin();
    const auto fin = productos.end();
    for (; it != fin && obtenidos.size() <= esperados.size(); ++it) {
        const auto& producto = *it;
        obtenidos.emplace_back(producto.first, producto.second);
        std::cout << "Producto " << producto.first << ':';
        imprimir_comercios(producto.second);
    }

    return comercios == esperados.front().second && desconocido_sin_comercios
        && obtenidos == esperados && it == fin ? 0 : 1;
}
