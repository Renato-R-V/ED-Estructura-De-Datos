/**
 * @file tests.cpp
 * @brief Tests para comprobar los ejercicios (ejecutar con `make test`).
 *
 * Los tests de los ejercicios fallan hasta que se implementen correctamente.
 */
#include <iostream>
#include <string>

#include "Juego.h"

static int fallos = 0;

#define CHECK(nombre, cond)                                                   \
    do {                                                                      \
        bool ok = (cond);                                                     \
        std::cout << (ok ? "  [ OK ] " : "  [FAIL] ") << nombre << "\n";      \
        if (!ok) ++fallos;                                                    \
    } while (0)

static const Ficha X = Ficha::ROJA;
static const Ficha O = Ficha::AMARILLA;

static void tests_base() {
    std::cout << "Base (deben pasar desde el principio)\n";
    CHECK("contraria", contraria(X) == O && contraria(O) == X);

    Tablero t;
    int fila0 = t.colocar(3, X);
    int fila1 = t.colocar(3, O);
    CHECK("gravedad: las fichas se apilan", fila0 == 0 && fila1 == 1 && t.ficha(1, 3) == O);
    CHECK("altura", t.altura(3) == 2 && t.altura(0) == 0);
    for (int i = 0; i < Tablero::FILAS; ++i)
        if (!t.columnaLlena(0)) t.colocar(0, X);
    CHECK("columna llena", t.columnaLlena(0) && !t.lleno());
    CHECK("repOk del tablero", t.repOk());

    Tablero h;
    for (int c = 0; c < 4; ++c) h.colocar(c, X);
    CHECK("4 en raya horizontal", h.hayCuatroEnRaya(X) && !h.hayCuatroEnRaya(O));

    Tablero v;
    for (int i = 0; i < 4; ++i) v.colocar(5, O);
    CHECK("4 en raya vertical", v.hayCuatroEnRaya(O) && !v.hayCuatroEnRaya(X));

    Jugador a("Ana", X), b("Beto", O);
    Juego g(a, b);
    CHECK("empieza el jugador 1", g.jugadorActual().nombre() == "Ana");
    g.jugar(0);
    CHECK("el turno alterna", g.jugadorActual().nombre() == "Beto");
    g.jugar(1); g.jugar(0); g.jugar(1); g.jugar(0); g.jugar(1); g.jugar(0);
    CHECK("gana el jugador 1", g.estado() == Estado::GANA_JUGADOR1 && g.jugador1().victorias() == 1);
    g.nuevaPartida();
    CHECK("nueva partida conserva victorias",
          g.estado() == Estado::EN_CURSO && g.tablero().altura(0) == 0 && g.jugador1().victorias() == 1);
}

static void tests_ejercicios() {
    std::cout << "Ejercicio 1: Tablero::hayDiagonal\n";
    Tablero asc;   // X en (0,0),(1,1),(2,2),(3,3)
    asc.colocar(0, X);
    asc.colocar(1, O); asc.colocar(1, X);
    asc.colocar(2, O); asc.colocar(2, O); asc.colocar(2, X);
    asc.colocar(3, O); asc.colocar(3, O); asc.colocar(3, O); asc.colocar(3, X);
    CHECK("diagonal ascendente", asc.hayCuatroEnRaya(X));
    CHECK("diagonal ascendente: no es de O", !asc.hayCuatroEnRaya(O));

    Tablero desc;  // X en (3,0),(2,1),(1,2),(0,3)
    desc.colocar(0, O); desc.colocar(0, O); desc.colocar(0, O); desc.colocar(0, X);
    desc.colocar(1, O); desc.colocar(1, O); desc.colocar(1, X);
    desc.colocar(2, O); desc.colocar(2, X);
    desc.colocar(3, X);
    CHECK("diagonal descendente", desc.hayCuatroEnRaya(X));

    Tablero tres;  // solo 3 en diagonal
    tres.colocar(0, X);
    tres.colocar(1, O); tres.colocar(1, X);
    tres.colocar(2, O); tres.colocar(2, O); tres.colocar(2, X);
    CHECK("3 en diagonal no es 4 en raya", !tres.hayCuatroEnRaya(X));

    Tablero borde;  // diagonal en el extremo derecho: (0,3),(1,4),(2,5),(3,6)
    borde.colocar(3, X);
    borde.colocar(4, O); borde.colocar(4, X);
    borde.colocar(5, O); borde.colocar(5, O); borde.colocar(5, X);
    borde.colocar(6, O); borde.colocar(6, O); borde.colocar(6, O); borde.colocar(6, X);
    CHECK("diagonal pegada al borde derecho", borde.hayCuatroEnRaya(X));

    std::cout << "Ejercicio 2: Tablero::quitar\n";
    Tablero q;
    q.colocar(3, X); q.colocar(3, O);
    Ficha quitada = q.quitar(3);
    CHECK("devuelve la ficha retirada", quitada == O);
    CHECK("baja la altura", q.altura(3) == 1);
    CHECK("la casilla queda vacia", q.ficha(1, 3) == Ficha::VACIA);
    CHECK("se mantiene el invariante", q.repOk());
    q.quitar(3);
    CHECK("se puede vaciar la columna", q.altura(3) == 0 && q.repOk());

    std::cout << "Ejercicio 3: Jugador::elegirColumnaAuto\n";
    Jugador pc("PC", X, true);
    Tablero gana;
    gana.colocar(0, X); gana.colocar(1, X); gana.colocar(2, X);
    CHECK("gana si puede (columna 4)", pc.elegirColumnaAuto(gana) == 3);

    Tablero bloquea;   // O amenaza con ganar solo en la columna 4
    bloquea.colocar(4, O); bloquea.colocar(5, O); bloquea.colocar(6, O);
    CHECK("bloquea al rival (columna 4)", pc.elegirColumnaAuto(bloquea) == 3);

    Tablero casi;
    for (int i = 0; i < Tablero::FILAS; ++i) casi.colocar(0, (i % 2) ? X : O);
    int c = pc.elegirColumnaAuto(casi);
    CHECK("devuelve columna valida y no llena", c >= 0 && c < Tablero::COLUMNAS && !casi.columnaLlena(c));
}

int main() {
    tests_base();
    tests_ejercicios();
    std::cout << "\n";
    if (fallos == 0) std::cout << "Todo correcto.\n";
    else std::cout << "Tests fallidos: " << fallos << "\n";
    return fallos == 0 ? 0 : 1;
}
