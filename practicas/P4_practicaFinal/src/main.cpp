#include "SistemaMatriculas.h"

#include <iostream>
#include <string>

int main() {
    SistemaMatriculas sistema;
    const std::string curso = "2026-27";

    // Registrar y listar estudiantes y asignaturas.
    sistema.altaEstudiante("E02", "Luis");
    sistema.altaEstudiante("E01", "Ana");
    sistema.crearAsignatura("ED", "Estructuras de Datos");
    sistema.crearAsignatura("MP", "Metodología de la Programación");

    std::cout << "Estudiantes\n";
    sistema.listarEstudiantesOrdenados();
    std::cout << "\nAsignaturas\n";
    sistema.listarAsignaturas();

    // Matricular a los estudiantes y consultar las matrículas.
    sistema.matricularEstudiante("E01", "ED");
    sistema.matricularEstudiante("E01", "MP");
    sistema.matricularEstudiante("E02", "ED");

    std::cout << "\nEstudiantes matriculados en ED\n";
    sistema.estudiantesPorAsignatura("ED");

    std::cout << "\nMatrículas de Ana\n";
    for (const auto& asignatura : sistema.consultarMatriculasEstudiante("E01")) {
        std::cout << asignatura.getCodigo() << " - " << asignatura.getNombre() << '\n';
    }

    // Crear el curso, calificar y mostrar la mejor nota de ED.
    sistema.crearCurso(curso);
    sistema.calificarEstudiante(curso, "E01", "ED", 9.5);
    sistema.calificarEstudiante(curso, "E02", "ED", 9.8);
    /*
    calificarEstudiante(...)
        └── curso.inscribir(...)
            └── curso.calificar(...)
    */

    std::cout << "\nMatrícula de honor de ED en " << curso << '\n';
    sistema.otorgarMatriculasHonor(curso, "ED", 1);

    // Retirar una matrícula y tramitar las bajas.
    sistema.desmatricularEstudiante("E01", "MP");
    sistema.bajaEstudiante("E02");
    sistema.eliminarAsignatura("MP");

    return 0;
}
