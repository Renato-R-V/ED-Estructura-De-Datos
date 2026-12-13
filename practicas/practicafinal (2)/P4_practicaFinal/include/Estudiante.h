/**
 * @file Estudiante.h
 * @brief Declaración de la clase Estudiante.
 */
#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include <string>

/** @brief Representa a un estudiante identificado por su ID. */
class Estudiante {
public:
    /**
     * @brief Construye un estudiante.
     * @param id Identificador del estudiante.
     * @param nombre Nombre del estudiante.
     */
    Estudiante(const std::string& id, const std::string& nombre);

    /** @return El identificador del estudiante. */
    std::string getId() const;

    /** @return El nombre del estudiante. */
    std::string getNombre() const;

    /**
     * @brief Compara los identificadores en orden lexicográfico.
     * @param otro Estudiante con el que se compara.
     * @return `true` si el ID de este estudiante precede al de @p otro.
     */
    bool operator<(const Estudiante& otro) const;

    /**
     * @brief Comprueba si ambos estudiantes tienen el mismo identificador.
     * @param otro Estudiante con el que se compara.
     * @return `true` si los identificadores coinciden.
     */
    bool operator==(const Estudiante& otro) const;

private:
    std::string id; ///< Clave utilizada para comparar los estudiantes.
    std::string nombre; ///< Nombre que se muestra en los listados.
};

#endif // ESTUDIANTE_H
