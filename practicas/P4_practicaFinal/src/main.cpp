#include "SistemaMatriculas.h"

#include <exception>
#include <iostream>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

void comprobar(bool condicion, const char* caso) {
    if (!condicion) {
        throw std::runtime_error(caso);
    }
    std::cout << "[OK] " << caso << '\n';
}

void probarListados(const SistemaMatriculas& sistema) {
    std::ostringstream salida;
    auto* salidaAnterior = std::cout.rdbuf(salida.rdbuf());
    try {
        sistema.listarEstudiantesOrdenados();
        sistema.listarAsignaturas();
    } catch (...) {
        std::cout.rdbuf(salidaAnterior);
        throw;
    }
    std::cout.rdbuf(salidaAnterior);

    const std::string listado = salida.str();
    comprobar(listado == "E01 - Ana\n"
                         "E02 - Luis\n"
                         "E03 - Marta\n"
                         "ED - Estructuras de Datos\n"
                         "MP - Metodología de la Programación\n",
              "Listados completos y ordenados por ID y por código");
    std::cout << listado << '\n';
}

void probarSistema() {
    SistemaMatriculas sistema;
    const Asignatura ed("ED", "Estructuras de Datos");
    const Asignatura mp("MP", "Metodología de la Programación");
    const std::set<Asignatura> soloED{ed};

    comprobar(sistema.altaEstudiante("E03", "Marta"), "Alta de Marta");
    comprobar(sistema.altaEstudiante("E01", "Ana"), "Alta de Ana");
    comprobar(sistema.altaEstudiante("E02", "Luis"), "Alta de Luis");
    comprobar(!sistema.altaEstudiante("E01", "Otro nombre"), "Rechazo de un ID duplicado");

    comprobar(sistema.crearAsignatura(mp.getCodigo(), mp.getNombre()), "Creación de MP");
    comprobar(sistema.crearAsignatura(ed.getCodigo(), ed.getNombre()), "Creación de ED");
    comprobar(!sistema.crearAsignatura("ED", "Otro nombre"), "Rechazo de un código duplicado");
    probarListados(sistema);

    comprobar(sistema.matricularEstudiante("E01", "MP"), "Matrícula de Ana en MP");
    comprobar(sistema.matricularEstudiante("E01", "ED"), "Matrícula de Ana en ED");
    comprobar(sistema.matricularEstudiante("E02", "ED"), "Dos estudiantes en la misma asignatura");
    comprobar(!sistema.matricularEstudiante("E01", "ED"), "Rechazo de una matrícula duplicada");
    comprobar(!sistema.matricularEstudiante("E99", "ED"), "Rechazo de un estudiante inexistente");
    comprobar(!sistema.matricularEstudiante("E01", "XX"), "Rechazo de una asignatura inexistente");
    comprobar(sistema.consultarMatriculasEstudiante("E01") == std::set<Asignatura>{ed, mp},
              "Consulta de un estudiante matriculado en dos asignaturas");
    comprobar(sistema.consultarMatriculasEstudiante("E03").empty(),
              "Consulta de un estudiante sin matrículas");

    comprobar(sistema.desmatricularEstudiante("E01", "MP"), "Desmatriculación de Ana en MP");
    comprobar(!sistema.desmatricularEstudiante("E01", "MP"), "Rechazo de una matrícula inexistente");
    comprobar(sistema.consultarMatriculasEstudiante("E01") == soloED,
              "La desmatriculación conserva las otras asignaturas");

    comprobar(sistema.matricularEstudiante("E01", "MP"), "Nueva matrícula de Ana en MP");
    comprobar(sistema.bajaEstudiante("E01"), "Baja de Ana con matrículas activas");
    comprobar(!sistema.bajaEstudiante("E01"), "Rechazo de la baja de un ID inexistente");

    bool consultaInexistenteDetectada = false;
    try {
        sistema.consultarMatriculasEstudiante("E01");
    } catch (const std::out_of_range&) {
        consultaInexistenteDetectada = true;
    }
    comprobar(consultaInexistenteDetectada, "Consulta de un ID inexistente");
    comprobar(sistema.altaEstudiante("E01", "Ana"), "Nueva alta del mismo ID");
    comprobar(sistema.consultarMatriculasEstudiante("E01").empty(),
              "La baja elimina todas las matrículas anteriores del estudiante");
    comprobar(sistema.consultarMatriculasEstudiante("E02") == soloED,
              "La baja conserva las matrículas de los demás estudiantes");

    comprobar(sistema.eliminarAsignatura("ED"), "Eliminación de ED con una matrícula activa");
    comprobar(sistema.consultarMatriculasEstudiante("E02").empty(),
              "La eliminación de una asignatura retira sus matrículas");
    comprobar(!sistema.eliminarAsignatura("ED"), "Rechazo de la eliminación de un código inexistente");
    comprobar(sistema.crearAsignatura(ed.getCodigo(), ed.getNombre()), "Nueva alta del mismo código");
    comprobar(sistema.consultarMatriculasEstudiante("E02").empty(),
              "La asignatura recreada empieza sin matrículas");
}

} // namespace

int main() {
    try {
        probarSistema();
        std::cout << "\nTodas las pruebas han pasado.\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "[ERROR] " << error.what() << '\n';
        return 1;
    }
}
