/**
 * @file Juego.h
 * @brief Especificación del TDA Juego (una partida de Conecta 4).
 */
#ifndef JUEGO_H
#define JUEGO_H

#include "Jugador.h"   // Juego usa Jugador...
#include "Tablero.h"   // ...y Tablero (y, a través de ellos, Ficha)

/** @brief Situación de una partida. */
enum class Estado { EN_CURSO, GANA_JUGADOR1, GANA_JUGADOR2, EMPATE };

/**
 * @brief TDA Juego: coordina un Tablero y dos Jugadores y aplica las reglas
 *        (turnos, victoria, empate).
 */
class Juego {
public:
    /**
     * @brief Crea una partida nueva. Empieza el jugador 1.
     * @pre j1.ficha() != j2.ficha()
     * @post estado() == EN_CURSO && tablero vacío
     */
    Juego(const Jugador& j1, const Jugador& j2);

    /** @brief Tablero actual (solo lectura). */
    const Tablero& tablero() const;

    /** @brief Jugador 1. */
    const Jugador& jugador1() const;

    /** @brief Jugador 2. */
    const Jugador& jugador2() const;

    /**
     * @brief Jugador al que le toca mover.
     * @pre estado() == EN_CURSO
     */
    const Jugador& jugadorActual() const;

    /** @brief Situación de la partida. */
    Estado estado() const;

    /**
     * @brief ¿Es legal jugar en esa columna ahora?
     * @post Devuelve true sii la partida está en curso, 0 <= col < COLUMNAS
     *       y la columna no está llena.
     */
    bool puedeJugar(int col) const;

    /**
     * @brief El jugador actual deja caer su ficha por una columna.
     * @pre puedeJugar(col)
     * @post - Si el movimiento completa un 4 en raya: estado() es la victoria de
     *         ese jugador y se le anota una victoria.
     *       - Si no y el tablero se llena: estado() == EMPATE.
     *       - En otro caso: pasa el turno al otro jugador.
     */
    void jugar(int col);

    /**
     * @brief Empieza una nueva partida con los mismos jugadores.
     * @post Tablero vacío, estado() == EN_CURSO, mueve el jugador 1.
     *       Las victorias acumuladas de los jugadores se conservan.
     */
    void nuevaPartida();

    /** @brief Comprueba el invariante de representación. */
    bool repOk() const;

private:
    Tablero tablero_; ///< Estado del tablero.
    Jugador j1_;      ///< Jugador 1.
    Jugador j2_;      ///< Jugador 2.
    int turno_;       ///< 1 ó 2.
    Estado estado_;   ///< Situación de la partida.
};

#endif // JUEGO_H
