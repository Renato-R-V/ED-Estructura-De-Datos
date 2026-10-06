/**
 * @file Jugador.h
 * @brief Especificación del TDA Jugador.
 */
#ifndef JUGADOR_H
#define JUGADOR_H

#include <string>

#include "Tablero.h"
#include "Ficha.h"

/**
 * @brief TDA Jugador: quién juega, con qué ficha, y cuántas partidas ha ganado.
 *        Puede ser humano o "automático" (controlado por el programa).
 */
class Jugador {
public:
    /**
     * @brief Constructor.
     * @pre !nombre.empty() && ficha != Ficha::VACIA
     * @post victorias() == 0
     */
    Jugador(const std::string& nombre, Ficha ficha, bool automatico = false);

    /** @brief Nombre del jugador. */
    const std::string& nombre() const;

    /** @brief Ficha con la que juega. */
    Ficha ficha() const;

    /** @brief ¿Lo controla el programa? */
    bool esAutomatico() const;

    /** @brief Partidas ganadas. */
    int victorias() const;

    /** @brief Suma una victoria. @post victorias() aumenta en 1. */
    void anotarVictoria();

    /**
     * @brief Elige la columna donde jugará un jugador automático.
     * @param t Tablero actual (no se modifica).
     * @pre esAutomatico() && !t.lleno()
     * @post Devuelve una columna válida y no llena.
     *
     * @note **EJERCICIO 3**: mejora la estrategia en Jugador.cpp. Ahora elige la
     * primera columna libre. Estrategia propuesta:
     *  1. Si puede ganar en un movimiento, lo hace.
     *  2. Si el rival puede ganar en su siguiente movimiento, lo bloquea.
     *  3. Si no, la primera columna libre (o la que se te ocurra).
     * Pista: trabaja sobre una *copia* del tablero (`Tablero copia(t);`)
     * para probar movimientos sin estropear el original.
     */
    int elegirColumnaAuto(const Tablero& t) const;

    /** @brief Comprueba el invariante de representación. */
    bool repOk() const;

private:
    std::string nombre_; ///< Nombre.
    Ficha ficha_;        ///< Ficha con la que juega.
    bool automatico_;    ///< true si lo controla el programa.
    int victorias_;      ///< Partidas ganadas.
};

#endif // JUGADOR_H
