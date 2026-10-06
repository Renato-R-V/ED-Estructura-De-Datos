/**
 * @file Ficha.h
 * @brief Especificación del TDA Ficha (tipo enumerado).
 */
#ifndef FICHA_H
#define FICHA_H

/**
 * @brief TDA Ficha: contenido posible de una casilla del tablero.
 *
 * Es el TDA más sencillo del proyecto: un tipo enumerado con tres valores.
 *
 *      AF(VACIA) = casilla sin ficha,
 *      AF(ROJA) = ficha del color rojo,
 *      AF(AMARILLA) = ficha del color amarillo.
 */
enum class Ficha { VACIA, ROJA, AMARILLA };

/**
 * @brief Carácter con el que se dibuja una ficha.
 * @post Devuelve '.' para VACIA, 'X' para ROJA y 'O' para AMARILLA.
 */
char aCaracter(Ficha f);

/**
 * @brief Ficha del jugador contrario.
 * @pre f != Ficha::VACIA
 * @post Devuelve ROJA si f es AMARILLA, y AMARILLA si f es ROJA.
 */
Ficha contraria(Ficha f);

#endif // FICHA_H
