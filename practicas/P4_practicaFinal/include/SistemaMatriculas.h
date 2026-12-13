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
#include "CursoAcademico.h"
#include "Estudiante.h"

/**
 * @brief Gestiona los estudiantes, las asignaturas y sus matrículas.
 * @invariant Cada clave del mapa de estudiantes coincide con el ID del estudiante.
 * @invariant Toda matrícula activa corresponde a un estudiante y una asignatura registrados.
 */
class SistemaMatriculas {
    private:
        std::map<std::string, Estudiante> estudiantes; ///< Registro de estudiantes por ID.
        std::set<Asignatura> asignaturas; ///< Catálogo ordenado por código.
        /// Matrículas activas agrupadas por asignatura.
        std::map<Asignatura, std::set<Estudiante>> matriculas;
        std::map<std::string, CursoAcademico> cursos; ///< Cursos y sus actas por identificador.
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
         * @brief Elimina un estudiante y todas sus matrículas activas.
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
         * @brief Elimina una asignatura y todas sus matrículas activas.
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
         * @brief Muestra los estudiantes matriculados en orden lexicográfico de ID.
         * @param codAsig Código de la asignatura.
         * @details Informa si la asignatura no está registrada o carece de matrículas.
         */
        void estudiantesPorAsignatura(const std::string& codAsig) const;

        /**
         * @brief Crea un curso académico con el acta vacía.
         * @param anio Identificador del curso académico, por ejemplo, `2026-27`.
         * @return `true` si se crea el curso o `false` si el año ya existe.
         */
        bool crearCurso(const std::string& anio);

        /**
         * @brief Registra una nota en el acta del curso indicado.
         * @param anio Identificador del curso académico.
         * @param idEst Identificador del estudiante.
         * @param codAsig Código de la asignatura.
         * @param nota Nota que se quiere registrar.
         * @return `true` si se guarda la nota o `false` si falta el curso,
         *         la matrícula activa o la nota está fuera de [0, 10].
         */
        bool calificarEstudiante(const std::string& anio, const std::string& idEst,
                                 const std::string& codAsig, double nota);

        /**
         * @brief Muestra las matrículas de honor de una asignatura en el curso indicado.
         * @param anio Identificador del curso académico.
         * @param codAsig Código de la asignatura.
         * @param k Número máximo de estudiantes que se muestran.
         * @return `true` si el curso existe o `false` si no está registrado.
         * @see CursoAcademico::otorgarMatriculasHonor
         */
        bool otorgarMatriculasHonor(const std::string& anio, const std::string& codAsig, int k) const;
};

#endif // SISTEMA_MATRICULAS_H
