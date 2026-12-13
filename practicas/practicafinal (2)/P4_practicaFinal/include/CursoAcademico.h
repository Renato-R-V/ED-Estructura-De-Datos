/**
 * @file CursoAcademico.h
 * @brief Declaración de la clase CursoAcademico.
 */
#ifndef CURSO_ACADEMICO_H
#define CURSO_ACADEMICO_H

#include <map>
#include <string>

#include "Asignatura.h"
#include "Estudiante.h"

/**
 * @brief Gestiona las inscripciones y calificaciones de un curso académico.
 * @invariant Cada nota está pendiente o tiene un valor entre 0 y 10.
 */
    class CursoAcademico {
    private:
        std::string anio; ///< Identificador del curso académico.
        /// Notas agrupadas por estudiante y asignatura.
        std::map<Estudiante, std::map<Asignatura, double>> actas;

    public:
        /**
         * @brief Inicializa un curso con el acta vacía.
         * @param anio Identificador del curso académico, por ejemplo, `2026-27`.
         */
        CursoAcademico(const std::string& anio);

        /** @return El identificador del curso académico. */
        std::string getAnio() const;

        /**
         * @brief Inscribe al estudiante en la asignatura con una nota pendiente.
         * @param est Estudiante que se inscribe.
         * @param asig Asignatura en la que se inscribe.
         * @return `true` si se añade la inscripción o `false` si ya existía.
         */
        bool inscribir(const Estudiante& est, const Asignatura& asig);

        /**
         * @brief Comprueba si una nota está dentro del intervalo permitido.
         * @param nota Nota que se quiere comprobar.
         * @return `true` si la nota está entre 0 y 10, ambos incluidos.
         */
        static bool esNotaValida(double nota);

        /**
         * @brief Registra o actualiza la nota de un estudiante inscrito.
         * @param est Estudiante al que se califica.
         * @param asig Asignatura que se califica.
         * @param nota Nota que se quiere registrar.
         * @return `true` si se guarda la nota o `false` si falta la inscripción
         *         o la nota está fuera del intervalo permitido.
         */
        bool calificar(const Estudiante& est, const Asignatura& asig, double nota);

        /**
         * @brief Muestra en consola hasta @p k estudiantes con nota en la asignatura.
         * @param asig Asignatura de la que se seleccionan las mejores notas.
         * @param k Número máximo de estudiantes que se muestran.
         * @details Presenta las notas de mayor a menor y prioriza el ID menor en
         *          caso de empate. Con un límite menor que uno, la salida está vacía.
         */
        void otorgarMatriculasHonor(const Asignatura& asig, int k) const;
};

#endif // CURSO_ACADEMICO_H
