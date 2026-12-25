/*
Ejercicio 2. Diccionario con hash polinómico
Fuente. 3.ejercicios-hashing.pdf, páginas 18–24.

Define un Diccionario<T, U> que use unordered_map y un functor my_hash.
El hash utiliza, como máximo, los primeros len elementos de la clave.
Se pondera cada elemento de índice i por factor elevado a i. Los valores
por defecto son len = 3 y factor = 28. hash_de permite comprobar la política
usada por el diccionario e insertar y buscar prueban su uso. Las claves
pueden compartir prefijo y seguir siendo claves distintas.
*/

#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>

template <class T, class U>
class Diccionario {
    class my_hash {
        unsigned int len;
        unsigned int factor;

    public:
        my_hash(unsigned int len = 3, unsigned int factor = 28);
        std::size_t operator()(const T& clave) const;
    };

    std::unordered_map<T, U, my_hash> datos;

public:
    Diccionario(unsigned int len = 3, unsigned int factor = 28);
    std::size_t hash_de(const T& clave) const;
    void insertar(const T& clave, const U& valor);
    const U* buscar(const T& clave) const;
};

int main() {
    Diccionario<std::string, int> diccionario;
    diccionario.insertar("abcde", 42);
    diccionario.insertar("abcxy", 17);

    const std::size_t primer_hash = diccionario.hash_de("abcde");
    const std::size_t segundo_hash = diccionario.hash_de("abcxy");
    const int* primero = diccionario.buscar("abcde");
    const int* segundo = diccionario.buscar("abcxy");
    const bool encuentra = primero && segundo && *primero == 42 && *segundo == 17;

    // Salida esperada (valores numéricos de los caracteres en ASCII)
    // Hashes: 80457 80457
    // Busca los dos valores: true
    std::cout << "Hashes: " << primer_hash << ' ' << segundo_hash << '\n'
              << "Busca los dos valores: " << std::boolalpha << encuentra << '\n';
    return primer_hash == 80457 && segundo_hash == 80457 && encuentra ? 0 : 1;
}
