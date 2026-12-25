/*
Ejercicio 3. Partidos ganados y recorrido de empates
Fuente: ej-iter.pdf, páginas 23–27.

La clase liga almacena los enfrentamientos en una lista. Implementa un
método que devuelva cuántos partidos ganó un equipo dado, tanto si era el
primer equipo como si era el segundo. Implementa también un iterador que
recorra únicamente los empates y los métodos begin() y end().
El constructor recibe los resultados para cargar la liga del ejemplo.
*/

#include <iostream>
#include <list>

struct enfrentamiento {
    unsigned char eq1, eq2;
    unsigned int puntos_eq1, puntos_eq2;
};

class liga {
    std::list<enfrentamiento> res;

public:
    explicit liga(const std::list<enfrentamiento>& resultados);
    int Ganados(unsigned char codigo);

    class iterator {
        std::list<enfrentamiento>::iterator it, final;
        friend class liga;

    public:
        enfrentamiento& operator*();
        iterator& operator++();
        bool operator==(const iterator& otro) const;
        bool operator!=(const iterator& otro) const;
    };

    iterator begin();
    iterator end();
};

int main() {
    liga temporada({
        {'A', 'B', 80, 75},
        {'A', 'C', 90, 95},
        {'B', 'C', 88, 88},
    });
    const int ganados_a = temporada.Ganados('A');
    const int ganados_b = temporada.Ganados('B');
    const int ganados_c = temporada.Ganados('C');

    // Salida esperada al ejecutar.
    // Ganados por A: 1
    // Ganados por B: 0
    // Ganados por C: 1
    // Empate: B-C 88-88
    std::cout << "Ganados por A: " << ganados_a << '\n'
              << "Ganados por B: " << ganados_b << '\n'
              << "Ganados por C: " << ganados_c << '\n';

    auto it = temporada.begin();
    const auto fin = temporada.end();
    if (it == fin) {
        std::cout << "Sin empates\n";
        return 1;
    }

    const auto& empate = *it;
    std::cout << "Empate: " << empate.eq1 << '-' << empate.eq2 << ' '
              << empate.puntos_eq1 << '-' << empate.puntos_eq2 << '\n';
    const bool empate_correcto = empate.eq1 == 'B' && empate.eq2 == 'C'
        && empate.puntos_eq1 == 88 && empate.puntos_eq2 == 88;
    ++it;

    return ganados_a == 1 && ganados_b == 0 && ganados_c == 1
        && empate_correcto && !(it != fin) ? 0 : 1;
}
