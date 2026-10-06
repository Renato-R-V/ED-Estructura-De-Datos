/**
 * @file main.cpp
 * @brief Programa principal: partida de Conecta 4 por consola.
 */
#include <iostream>
#include <string>

#include "Juego.h"

/** @brief Pide una columna (1..7) al usuario. Devuelve -1 si se acaba la entrada. */
static int leerColumna(const Juego& juego) {
    while (true) {
        std::cout << "Columna (1-" << Tablero::COLUMNAS << "): ";
        int c;
        if (!(std::cin >> c)) {
            if (std::cin.eof()) return -1;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        if (juego.puedeJugar(c - 1)) return c - 1;
        std::cout << "Movimiento no valido.\n";
    }
}

static void mostrarResultado(const Juego& j) {
    switch (j.estado()) {
        case Estado::GANA_JUGADOR1: std::cout << "¡Gana " << j.jugador1().nombre() << "!\n"; break;
        case Estado::GANA_JUGADOR2: std::cout << "¡Gana " << j.jugador2().nombre() << "!\n"; break;
        case Estado::EMPATE:        std::cout << "Empate.\n"; break;
        default: break;
    }
}

int main() {
    std::string nombre;
    char vsMaquina = 's';

    std::cout << "Nombre del jugador 1 (X): ";
    std::cin >> nombre;
    std::cout << "¿Jugar contra la máquina? (s/n): ";
    std::cin >> vsMaquina;

    Jugador j1(nombre.empty() ? "Jugador1" : nombre, Ficha::ROJA);
    Jugador j2("Jugador2", Ficha::AMARILLA);
    if (vsMaquina == 's' || vsMaquina == 'S') {
        j2 = Jugador("Maquina", Ficha::AMARILLA, true);
    } else {
        std::cout << "Nombre del jugador 2 (O): ";
        std::cin >> nombre;
        j2 = Jugador(nombre.empty() ? "Jugador2" : nombre, Ficha::AMARILLA);
    }

    Juego juego(j1, j2);
    char otra = 's';
    while (otra == 's' || otra == 'S') {
        while (juego.estado() == Estado::EN_CURSO) {
            std::cout << "\n" << juego.tablero();
            const Jugador& actual = juego.jugadorActual();
            std::cout << "Turno de " << actual.nombre() << " (" << aCaracter(actual.ficha()) << ")\n";

            int col;
            if (actual.esAutomatico()) {
                col = actual.elegirColumnaAuto(juego.tablero());
                std::cout << "La máquina juega en la columna " << col + 1 << "\n";
            } else {
                col = leerColumna(juego);
                if (col < 0) return 0;
            }
            juego.jugar(col);
        }
        std::cout << "\n" << juego.tablero();
        mostrarResultado(juego);
        std::cout << "Marcador: " << juego.jugador1().nombre() << " " << juego.jugador1().victorias()
                  << " - " << juego.jugador2().victorias() << " " << juego.jugador2().nombre() << "\n";

        std::cout << "¿Otra partida? (s/n): ";
        if (!(std::cin >> otra)) break;
        if (otra == 's' || otra == 'S') juego.nuevaPartida();
    }
    return 0;
}
