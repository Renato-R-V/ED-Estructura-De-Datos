/**
 * @file Tablero.h
 * @brief Especificación del TDA Tablero (rejilla de 6 filas x 7 columnas con gravedad).
 */
#ifndef TABLERO_H
#define TABLERO_H

#include <iosfwd>

#include "Ficha.h"   // El Tablero depende del TDA Ficha

/**
 * @brief TDA Tablero: rejilla donde las fichas se dejan caer por una columna
 *        y se apilan de abajo hacia arriba.
 *
 * @par Representación
 * - `celdas_[fila][col]`: matriz de Fichas. La fila 0 es la **inferior**.
 * - `alturas_[col]`: número de fichas que hay en cada columna.
 */
class Tablero {
public:
    /** @brief Dimensiones del tablero. */
    enum { FILAS = 6, COLUMNAS = 7 };

    /** @brief Constructor. 
     * @post Tablero vacío (todas las alturas a 0). 
     */
    Tablero();

    /**
     * @brief Consulta una casilla.
     * @pre 0 <= fila < FILAS && 0 <= col < COLUMNAS
     * @return La ficha de esa casilla (VACIA si no hay ninguna).
     */
    Ficha ficha(int fila, int col) const;

    /**
     * @brief Número de fichas de una columna.
     * @pre 0 <= col < COLUMNAS
     */
    int altura(int col) const;

    /**
     * @brief ¿La columna está llena?
     * @pre 0 <= col < COLUMNAS
     * @post Devuelve true sii altura(col) == FILAS.
     */
    bool columnaLlena(int col) const;

    /** @brief ¿Están llenas todas las columnas? */
    bool lleno() const;

    /**
     * @brief Deja caer una ficha por una columna.
     * @param col Columna elegida.
     * @param f Ficha a colocar.
     * @pre 0 <= col < COLUMNAS && !columnaLlena(col) && f != Ficha::VACIA
     * @post altura(col) aumenta en 1 y la ficha queda en la casilla más baja libre.
     * @return La fila donde ha quedado la ficha.
     */
    int colocar(int col, Ficha f);

    /**
     * @brief Retira la ficha de más arriba de una columna (deshace un movimiento).
     * @pre 0 <= col < COLUMNAS && altura(col) > 0
     * @post altura(col) disminuye en 1 y la casilla liberada queda VACIA.
     * @return La ficha que se ha retirado.
     *
     * @note **EJERCICIO 2**: implementarlo en Tablero.cpp
     * (ahora no hace nada y devuelve VACIA).
     */
    Ficha quitar(int col);

    /**
     * @brief ¿Hay cuatro fichas consecutivas de `f` en horizontal, vertical o diagonal?
     * @pre f != Ficha::VACIA
     * @post Devuelve true sii existe una línea de 4 casillas contiguas con la ficha f.
     *
     * @note Las líneas horizontales y verticales ya están implementadas.
     * **EJERCICIO 1**: implementa las diagonales (ver hayDiagonal()).
     */
    bool hayCuatroEnRaya(Ficha f) const;

    /** @brief Comprueba el invariante de representación. */
    bool repOk() const;

private:
    Ficha celdas_[FILAS][COLUMNAS]; ///< Casillas (fila 0 = abajo).
    int alturas_[COLUMNAS];         ///< Fichas por columna.

    /** @brief Línea horizontal de 4 fichas `f`. */
    bool hayHorizontal(Ficha f) const;

    /** @brief Línea vertical de 4 fichas `f`. */
    bool hayVertical(Ficha f) const;

    /**
     * @brief Línea diagonal de 4 fichas `f`, en cualquiera de las dos direcciones
     *        (↗ y ↘).
     *
     * @note **EJERCICIO 1**: implementarlo en Tablero.cpp (ahora devuelve siempre false).
     * Pista: fíjate en cómo se recorren hayHorizontal() y hayVertical(); en una
     * diagonal, ¿cómo cambian fila y columna en cada paso?
     */
    bool hayDiagonal(Ficha f) const;
};

/** @brief Dibuja el tablero en un flujo de salida (con los números de columna 1..7). */
std::ostream& operator<<(std::ostream& os, const Tablero& t);

#endif // TABLERO_H
