/*
Ejercicio 3. Clasificación dinámica de equipos
Fuente. 3.ejercicios-hashing.pdf, páginas 25–44.

Agregar incorpora un equipo al final. Retar devuelve el equipo situado
inmediatamente por encima. Cambiar intercambia las posiciones i e i-1.
El ejemplo de las páginas 29 y 42 usa índices desde cero. Para Retar y
Cambiar se supone que el equipo que sube tiene una posición mayor que cero.
Combina un índice hash por nombre con acceso directo por posición.
*/

#include <cstddef>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

class Clasificacion {
    std::unordered_map<std::string, std::size_t> posicion;
    std::vector<const std::string*> por_posicion;

public:
    void Agregar(const std::string& equipo);
    std::string Retar(const std::string& equipo) const;
    void Cambiar(std::size_t i);
};

int main() {
    Clasificacion liga;
    for (const char* equipo : {"R. Madrid", "Valencia", "Deportivo", "At. Madrid", "Sevilla", "Betis"}) {
        liga.Agregar(equipo);
    }

    const std::string antes = liga.Retar("Sevilla");
    liga.Cambiar(4);
    const std::string despues = liga.Retar("Sevilla");
    const std::string rival_atletico = liga.Retar("At. Madrid");
    liga.Agregar("Nuevo");
    const std::string rival_nuevo = liga.Retar("Nuevo");

    // Salida esperada
    // Antes: At. Madrid
    // Después: Deportivo
    // Rival de At. Madrid: Sevilla
    // Rival de Nuevo: Betis
    std::cout << "Antes: " << antes << '\n'
              << "Después: " << despues << '\n'
              << "Rival de At. Madrid: " << rival_atletico << '\n'
              << "Rival de Nuevo: " << rival_nuevo << '\n';
    return antes == "At. Madrid" && despues == "Deportivo" &&
           rival_atletico == "Sevilla" && rival_nuevo == "Betis" ? 0 : 1;
}
