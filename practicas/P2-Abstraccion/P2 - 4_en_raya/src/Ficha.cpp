/**
 * @file Ficha.cpp
 * @brief Implementación del TDA Ficha.
 */
#include "Ficha.h"

#include <cassert>

char aCaracter(Ficha f) {
    switch (f) {
        case Ficha::ROJA:     return 'X';
        case Ficha::AMARILLA: return 'O';
        default:              return '.';
    }
}

Ficha contraria(Ficha f) {
    assert(f != Ficha::VACIA && "Precondicion violada: f != VACIA");
    return (f == Ficha::ROJA) ? Ficha::AMARILLA : Ficha::ROJA;
}
