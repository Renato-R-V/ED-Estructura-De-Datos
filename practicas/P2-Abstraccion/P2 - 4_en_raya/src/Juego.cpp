/**
 * @file Juego.cpp
 * @brief Implementación del TDA Juego.
 */
#include "Juego.h"

#include <cassert>

Juego::Juego(const Jugador& j1, const Jugador& j2)
    : tablero_(), j1_(j1), j2_(j2), turno_(1), estado_(Estado::EN_CURSO) {
    assert(j1.ficha() != j2.ficha() && "Precondicion violada: fichas distintas");
    assert(repOk());
}

const Tablero& Juego::tablero() const { return tablero_; }
const Jugador& Juego::jugador1() const { return j1_; }
const Jugador& Juego::jugador2() const { return j2_; }
Estado Juego::estado() const { return estado_; }

const Jugador& Juego::jugadorActual() const {
    assert(estado_ == Estado::EN_CURSO && "Precondicion violada: partida en curso");
    return (turno_ == 1) ? j1_ : j2_;
}

bool Juego::puedeJugar(int col) const {
    return estado_ == Estado::EN_CURSO && col >= 0 && col < Tablero::COLUMNAS &&
           !tablero_.columnaLlena(col);
}

void Juego::jugar(int col) {
    assert(puedeJugar(col) && "Precondicion violada: movimiento no permitido");
    Jugador& actual = (turno_ == 1) ? j1_ : j2_;

    tablero_.colocar(col, actual.ficha());

    if (tablero_.hayCuatroEnRaya(actual.ficha())) {
        actual.anotarVictoria();
        estado_ = (turno_ == 1) ? Estado::GANA_JUGADOR1 : Estado::GANA_JUGADOR2;
    } else if (tablero_.lleno()) {
        estado_ = Estado::EMPATE;
    } else {
        turno_ = (turno_ == 1) ? 2 : 1;
    }
    assert(repOk());
}

void Juego::nuevaPartida() {
    tablero_ = Tablero();
    turno_ = 1;
    estado_ = Estado::EN_CURSO;
    assert(repOk());
}

bool Juego::repOk() const {
    if (!tablero_.repOk() || !j1_.repOk() || !j2_.repOk()) return false;
    if (j1_.ficha() == j2_.ficha()) return false;
    if (turno_ != 1 && turno_ != 2) return false;
    bool seguiria = !tablero_.hayCuatroEnRaya(j1_.ficha()) &&
                    !tablero_.hayCuatroEnRaya(j2_.ficha()) && !tablero_.lleno();
    return (estado_ == Estado::EN_CURSO) == seguiria;
}
