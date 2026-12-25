/*
Sondeo fijo y cuadrático
Fuente: 3.ejercicios-hashing.pdf, páginas 60, 74 y 76.

Devuelve las primeras sondas de una tabla cerrada, contando el índice
inicial como primera sonda. En el caso fijo se usa el mismo salto cada
vez. Para el cuadrático, usa los desplazamientos 0, 1², 2², 3²... o
0, +1², -1², +2², -2²... cuando se activa el signo alterno.
Los casos de prueba instancian las fórmulas con tamaños 8 y 7.
*/

#include <iostream>
#include <vector>

std::vector<int> sondas_fijas(int inicial, int salto, int capacidad, int intentos);
std::vector<int> sondas_cuadraticas(int inicial, int capacidad, int intentos, bool signo_alterno);

int main() {
    const auto fijo8 = sondas_fijas(0, 2, 8, 5);
    const auto fijo7 = sondas_fijas(0, 2, 7, 7);
    const auto cuadratico = sondas_cuadraticas(0, 7, 4, false);
    const auto alterno = sondas_cuadraticas(0, 7, 7, true);

    // Salida esperada al ejecutar.
    // Fijo, tamaño 8: 0 2 4 6 0
    // Fijo, tamaño 7: 0 2 4 6 1 3 5
    // Cuadrático: 0 1 4 2
    // Cuadrático alterno: 0 1 6 4 3 2 5
    const auto mostrar = [](const char* titulo, const std::vector<int>& sondas) {
        std::cout << titulo;
        for (int sonda : sondas) {
            std::cout << ' ' << sonda;
        }
        std::cout << '\n';
    };
    mostrar("Fijo, tamaño 8:", fijo8);
    mostrar("Fijo, tamaño 7:", fijo7);
    mostrar("Cuadrático:", cuadratico);
    mostrar("Cuadrático alterno:", alterno);

    const bool correcto = fijo8 == std::vector<int>{0, 2, 4, 6, 0}
                       && fijo7 == std::vector<int>{0, 2, 4, 6, 1, 3, 5}
                       && cuadratico == std::vector<int>{0, 1, 4, 2}
                       && alterno == std::vector<int>{0, 1, 6, 4, 3, 2, 5};
    return correcto ? 0 : 1;
}
