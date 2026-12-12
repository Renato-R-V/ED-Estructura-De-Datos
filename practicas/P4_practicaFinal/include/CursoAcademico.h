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

/** @brief Gestiona las inscripciones y calificaciones de un curso académico. */
    class CursoAcademico {
    private:
        std::string anio;
        std::map<Estudiante, std::map<Asignatura, double>> actas;
        
    public:
        /** @brief Inicializa un curso con el acta vacía. */
        CursoAcademico(const std::string& anio);

        /** @return El identificador del curso académico. */
        std::string getAnio() const;

        /**
         * @brief Inscribe al estudiante en la asignatura con una nota pendiente.
         * @return `true` si se añade la inscripción o `false` si ya existía.
         */
        bool inscribir(const Estudiante& est, const Asignatura& asig);

        /** @return Si la nota está entre 0 y 10, ambos incluidos. */
        static bool esNotaValida(double nota);
        // static para que no haga falta cerar instancia para llamarse

        /**
         * @brief Registra o actualiza la nota de un estudiante inscrito.
         * @return `true` si se guarda la nota o `false` si falta la inscripción
         *         o la nota está fuera del intervalo permitido.
         */
        bool calificar(const Estudiante& est, const Asignatura& asig, double nota);

        /**
     private:
        std::string anio;
        std::map<Estudiante, std::map<Asignatura, double>> actas;  * @brief Muestra hasta k estudiantes calificados en la asignatura.
        * @param asig Asignatura de la que se seleccionan las mejores notas.
        * @param k Máximo de matrículas de honor que se conceden.
        * @details Ordena por nota descendente y, en caso de empate, por ID ascendente.
        */
        void otorgarMatriculasHonor(const Asignatura& asig, int k) const;
};

#endif // CURSO_ACADEMICO_H
