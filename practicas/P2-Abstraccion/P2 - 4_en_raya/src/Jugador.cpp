/**
 * @file Jugador.cpp
 * @brief Implementación del TDA Jugador.
 */
#include "Jugador.h"

#include <cassert>

#include "Tablero.h"   // Aquí sí necesitamos la definición completa

Jugador::Jugador(const std::string& nombre, Ficha ficha, bool automatico)
    : nombre_(nombre), ficha_(ficha), automatico_(automatico), victorias_(0) {
    assert(!nombre.empty() && ficha != Ficha::VACIA && "Precondicion violada");
    assert(repOk());
}

const std::string& Jugador::nombre() const { return nombre_; }
Ficha Jugador::ficha() const { return ficha_; }
bool Jugador::esAutomatico() const { return automatico_; }
int Jugador::victorias() const { return victorias_; }

void Jugador::anotarVictoria() {
    ++victorias_;
    assert(repOk());
}

bool Jugador::repOk() const {
    return !nombre_.empty() && ficha_ != Ficha::VACIA && victorias_ >= 0;
}

// ---------------------------------------------------------------------
// EJERCICIO 3: mejorar la estrategia del jugador automático
// ---------------------------------------------------------------------
int Jugador::elegirColumnaAuto(const Tablero& t) const {
    assert(automatico_ && !t.lleno() && "Precondicion violada");
    // TODO: implementa la estrategia descrita en Jugador.h.
    // De momento: primera columna con hueco.
    for (int c = 0; c < Tablero::COLUMNAS; ++c)
        if (!t.columnaLlena(c)) return c;
    return 0; // inalcanzable por la precondición
}
