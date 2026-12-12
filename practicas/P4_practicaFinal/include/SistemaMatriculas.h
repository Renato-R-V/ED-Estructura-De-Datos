/**
 * @file SistemaMatriculas.h
 * @brief Declaración del sistema de gestión de matrículas.
 */
#ifndef SISTEMA_MATRICULAS_H
#define SISTEMA_MATRICULAS_H

#include <map>
#include <set>
#include <string>

#include "Asignatura.h"
#include "Estudiante.h"

/**
 * @brief Gestiona los estudiantes, las asignaturas y sus matrículas.
 * @invariant Cada clave del mapa de estudiantes coincide con el ID del estudiante.
 * @invariant Toda matrícula corresponde a un estudiante y una asignatura registrados.
 */
class SistemaMatriculas {
    private:
        std::map<std::string, Estudiante> estudiantes;
        std::set<Asignatura> asignaturas;
        std::map<Asignatura, std::set<Estudiante>> matriculas;
    public:
        /** @brief Inicializa un sistema vacío. */
        SistemaMatriculas();

        /**
         * @brief Registra un estudiante.
         * @param id Identificador del estudiante.
         * @param nombre Nombre del estudiante.
         * @return `true` si se registra el estudiante, `false` si el ID ya existe.
         */
        bool altaEstudiante(const std::string& id, const std::string& nombre);

        /**
         * @brief Elimina un estudiante y todas sus matrículas.
         * @param id Identificador del estudiante.
         * @return `true` si se elimina el estudiante, `false` si el ID no existe.
         */
        bool bajaEstudiante(const std::string& id);

        /**
         * @brief Registra una asignatura.
         * @param codigo Código de la asignatura.
         * @param nombre Nombre de la asignatura.
         * @return `true` si se registra la asignatura, `false` si el código ya existe.
         */
        bool crearAsignatura(const std::string& codigo, const std::string& nombre);

        /**
         * @brief Elimina una asignatura y todas las matrículas asociadas.
         * @param codigo Código de la asignatura.
         * @return `true` si se elimina la asignatura, `false` si el código no existe.
         */
        bool eliminarAsignatura(const std::string& codigo);

        /**
         * @brief Matricula a un estudiante en una asignatura.
         * @param idEst Identificador del estudiante.
         * @param codAsig Código de la asignatura.
         * @return `true` si se crea la matrícula, `false` si falta el estudiante o la
         *         asignatura, o si la matrícula ya existe.
         */
        bool matricularEstudiante(const std::string& idEst, const std::string& codAsig);

        /**
         * @brief Elimina la matrícula de un estudiante en una asignatura.
         * @param idEst Identificador del estudiante.
         * @param codAsig Código de la asignatura.
         * @return `true` si se elimina la matrícula, `false` si no existe.
         */
        bool desmatricularEstudiante(const std::string& idEst, const std::string& codAsig);

        /**
         * @brief Consulta las asignaturas en las que está matriculado un estudiante.
         * @param idEst Identificador del estudiante.
         * @return Asignaturas ordenadas por código. El conjunto está vacío si el
         *         estudiante carece de matrículas.
         * @throws std::out_of_range Si el estudiante no está registrado.
         */
        std::set<Asignatura> consultarMatriculasEstudiante(const std::string& idEst) const;

        /** @brief Muestra en consola los estudiantes en orden lexicográfico de ID. */
        void listarEstudiantesOrdenados() const;

        /** @brief Muestra en consola las asignaturas en orden lexicográfico de código. */
        void listarAsignaturas() const;

        /**
         * @brief Consulta los estudiantes matriculados en una asignatura.
         * @param codAsig Código de la asignatura.
         * @return Estudiantes ordenados por ID.
         * @throws std::out_of_range Si la asignatura no está registrada.
         */
        std::set<Estudiante> estudiantesPorAsignatura(const std::string& codAsig) const;

        /**
         * @brief Carga estudiantes desde un fichero de texto (`id;nombre`).
         * @param rutaFichero Ruta al fichero de estudiantes.
         * @return Número de estudiantes nuevos cargados.
         * @throws std::runtime_error Si no se puede abrir el fichero.
         */
        std::size_t cargarEstudiantes(const std::string& rutaFichero);

        /**
         * @brief Carga asignaturas desde un fichero de texto (`codigo;nombre`).
         * @param rutaFichero Ruta al fichero de asignaturas.
         * @return Número de asignaturas nuevas cargadas.
         * @throws std::runtime_error Si no se puede abrir el fichero.
         */
        std::size_t cargarAsignaturas(const std::string& rutaFichero);

        /**
         * @brief Carga matrículas desde un fichero de texto (`idEst;codAsig`).
         * @param rutaFichero Ruta al fichero de matrículas.
         * @return Número de matrículas nuevas realizadas.
         * @throws std::runtime_error Si no se puede abrir el fichero.
         */
        std::size_t cargarMatriculas(const std::string& rutaFichero);
};


#endif // SISTEMA_MATRICULAS_H
