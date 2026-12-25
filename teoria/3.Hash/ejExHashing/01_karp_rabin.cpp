/*
Ejercicio 1. Búsqueda de una cadena en un texto
Fuente. 3.ejercicios-hashing.pdf, páginas 3–16.

Implementa Fuerza_Bruta y Karp_Rabin. Ambas funciones devuelven el índice
(desde cero) de la primera aparición de cadena en texto, o -1 si no aparece.
Karp_Rabin debe confirmar la igualdad cuando coincidan los hashes.
La diapositiva usa una ventana genérica. Aquí se fija un ejemplo concreto.
*/

#include <iostream>
#include <string>

int Fuerza_Bruta(const std::string& texto, const std::string& cadena);
int Karp_Rabin(const std::string& texto, const std::string& cadena);

int main() {
    const std::string texto = "estructuras de datos";
    const int directa = Fuerza_Bruta(texto, "datos");
    const int con_hash = Karp_Rabin(texto, "datos");
    const int ausente_directa = Fuerza_Bruta(texto, "arbol");
    const int ausente_hash = Karp_Rabin(texto, "arbol");

    // Salida esperada
    // datos: 15 15
    // arbol: -1 -1
    std::cout << "datos: " << directa << ' ' << con_hash << '\n'
              << "arbol: " << ausente_directa << ' ' << ausente_hash << '\n';
    return directa == 15 && con_hash == 15 && ausente_directa == -1 && ausente_hash == -1 ? 0 : 1;
}
