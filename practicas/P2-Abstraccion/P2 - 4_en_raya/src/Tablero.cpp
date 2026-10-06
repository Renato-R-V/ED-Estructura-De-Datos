/**
 * @file Tablero.cpp
 * @brief Implementación del TDA Tablero.
 */
#include "Tablero.h"

#include <cassert>
#include <ostream>

Tablero::Tablero() {
    for (int c = 0; c < COLUMNAS; ++c) {
        alturas_[c] = 0;
        for (int f = 0; f < FILAS; ++f) celdas_[f][c] = Ficha::VACIA;
    }
    assert(repOk());
}

Ficha Tablero::ficha(int fila, int col) const {
    assert(fila >= 0 && fila < FILAS && col >= 0 && col < COLUMNAS);
    return celdas_[fila][col];
}

int Tablero::altura(int col) const {
    assert(col >= 0 && col < COLUMNAS);
    return alturas_[col];
}

bool Tablero::columnaLlena(int col) const {
    assert(col >= 0 && col < COLUMNAS);
    return alturas_[col] == FILAS;
}

bool Tablero::lleno() const {
    for (int c = 0; c < COLUMNAS; ++c)
        if (!columnaLlena(c)) return false;
    return true;
}

int Tablero::colocar(int col, Ficha f) {
    assert(col >= 0 && col < COLUMNAS && "Precondicion violada: columna valida");
    assert(!columnaLlena(col) && "Precondicion violada: columna llena");
    assert(f != Ficha::VACIA && "Precondicion violada: ficha != VACIA");
    int fila = alturas_[col];
    celdas_[fila][col] = f;
    ++alturas_[col];
    assert(repOk());
    return fila;
}

bool Tablero::repOk() const {
    for (int c = 0; c < COLUMNAS; ++c) {
        if (alturas_[c] < 0 || alturas_[c] > FILAS) return false;
        for (int f = 0; f < FILAS; ++f) {
            bool ocupada = (celdas_[f][c] != Ficha::VACIA);
            if (ocupada != (f < alturas_[c])) return false;
        }
    }
    return true;
}

bool Tablero::hayCuatroEnRaya(Ficha f) const {
    assert(f != Ficha::VACIA && "Precondicion violada: f != VACIA");
    return hayHorizontal(f) || hayVertical(f) || hayDiagonal(f);
}

bool Tablero::hayHorizontal(Ficha f) const {
    for (int fila = 0; fila < FILAS; ++fila)
        for (int c = 0; c + 3 < COLUMNAS; ++c)
            if (celdas_[fila][c] == f && celdas_[fila][c + 1] == f &&
                celdas_[fila][c + 2] == f && celdas_[fila][c + 3] == f)
                return true;
    return false;
}

bool Tablero::hayVertical(Ficha f) const {
    for (int c = 0; c < COLUMNAS; ++c)
        for (int fila = 0; fila + 3 < FILAS; ++fila)
            if (celdas_[fila][c] == f && celdas_[fila + 1][c] == f &&
                celdas_[fila + 2][c] == f && celdas_[fila + 3][c] == f)
                return true;
    return false;
}

// ---------------------------------------------------------------------
// EJERCICIO 1: implementar hayDiagonal
// ---------------------------------------------------------------------
bool Tablero::hayDiagonal(Ficha f) const {
    (void)f;
    // TODO: sustituye esta línea por tu implementación.
    return false;
}

// ---------------------------------------------------------------------
// EJERCICIO 2: implementar quitar
// ---------------------------------------------------------------------
Ficha Tablero::quitar(int col) {
    (void)col;
    // TODO: sustituye esta línea por tu implementación.
    return Ficha::VACIA;
}

std::ostream& operator<<(std::ostream& os, const Tablero& t) {
    for (int f = Tablero::FILAS - 1; f >= 0; --f) {
        os << '|';
        for (int c = 0; c < Tablero::COLUMNAS; ++c) os << aCaracter(t.ficha(f, c)) << '|';
        os << '\n';
    }
    for (int c = 0; c < Tablero::COLUMNAS; ++c) os << ' ' << (c + 1);
    os << '\n';
    return os;
}
