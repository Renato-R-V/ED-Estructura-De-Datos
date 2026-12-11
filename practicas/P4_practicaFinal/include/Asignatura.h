/**
 * @file Asignatura.h
 * @brief Declaración de la clase Asignatura.
 */
#ifndef ASIGNATURA_H
#define ASIGNATURA_H

#include <string>

/** @brief Representa a una asignatura identificada por su código. */
class Asignatura {
public:
    /**
     * @brief Construye una asignatura.
     * @param codigo Código de la asignatura.
     * @param nombre Nombre de la asignatura.
     */
    Asignatura(const std::string& codigo, const std::string& nombre);

    /** @return El código de la asignatura. */
    std::string getCodigo() const;

    /** @return El nombre de la asignatura. */
    std::string getNombre() const;

    /** @brief Compara los códigos en orden lexicográfico. */
    bool operator<(const Asignatura& otra) const;

    /** @brief Comprueba si ambas asignaturas tienen el mismo código. */
    bool operator==(const Asignatura& otra) const;

private:
    std::string codigo;
    std::string nombre;
};

#endif // ASIGNATURA_H
