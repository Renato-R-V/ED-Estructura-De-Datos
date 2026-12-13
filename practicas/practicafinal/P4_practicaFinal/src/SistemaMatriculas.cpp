#include "SistemaMatriculas.h"

#include <iostream>
#include <stdexcept>

SistemaMatriculas::SistemaMatriculas():
    estudiantes(),
    asignaturas(),
    matriculas(),
    cursos() {}

bool SistemaMatriculas::altaEstudiante(const std::string& id, const std::string& nombre) {
    // más rápido que inset para crear a partir de argm del constructor
    return estudiantes.emplace(id, Estudiante(id, nombre)).second;
}

bool SistemaMatriculas::bajaEstudiante(const std::string& id) {
    const auto it_estudiante = estudiantes.find(id);
    if (it_estudiante == estudiantes.end()) {
        return false;
    }

    // vamos a eliminar al estudiante de todas las asignaturas en las que este
    // por eso recorremos todas las asignaturas 
    for (auto& grupo : matriculas) {
        grupo.second.erase(it_estudiante->second);
    }

    // lo eliminamos de nuestro map de estudiantes
    estudiantes.erase(it_estudiante);
    return true;
}

bool SistemaMatriculas::crearAsignatura(const std::string& codigo, const std::string& nombre) {
    return asignaturas.emplace(codigo, nombre).second;
}

bool SistemaMatriculas::eliminarAsignatura(const std::string& codigo) {
    // La comparación de asignaturas solo utiliza el código.
    const auto it_asignatura = asignaturas.find(Asignatura(codigo, ""));
    if (it_asignatura == asignaturas.end()) {
        return false;
    }

    matriculas.erase(*it_asignatura); 
    // tb valdria matriculas.erase(Asignatura(codigo, ""));
    
    asignaturas.erase(it_asignatura);
    return true;
}

bool SistemaMatriculas::matricularEstudiante(const std::string& idEst, const std::string& codAsig) {
    const auto it_estudiante = estudiantes.find(idEst);
    const auto it_asignatura = asignaturas.find(Asignatura(codAsig, ""));
    if (it_estudiante == estudiantes.end() || it_asignatura == asignaturas.end()) {
        return false;
    }

    return matriculas[*it_asignatura].insert(it_estudiante->second).second;
}

bool SistemaMatriculas::desmatricularEstudiante(const std::string& idEst, const std::string& codAsig) {
    const auto it_estudiante = estudiantes.find(idEst);
    const auto it_grupo = matriculas.find(Asignatura(codAsig, ""));
    if (it_estudiante == estudiantes.end() || it_grupo == matriculas.end()) {
        return false;
    }

    return it_grupo->second.erase(it_estudiante->second) != 0;
}

std::set<Asignatura> SistemaMatriculas::consultarMatriculasEstudiante(const std::string& idEst) const {
    const auto it_estudiante = estudiantes.find(idEst);
    if (it_estudiante == estudiantes.end()) {
        throw std::out_of_range("No existe un estudiante con ID " + idEst);
    }

    std::set<Asignatura> resultado;
    for (const auto& grupo : matriculas) {
        const auto& inscritos = grupo.second;
        if (inscritos.find(it_estudiante->second) != inscritos.end()) {
            // El mapa ya se recorre en orden de código.
            resultado.insert(resultado.end(), grupo.first);
        }
    }
    return resultado;
}

void SistemaMatriculas::listarEstudiantesOrdenados() const {
    for (const auto& entrada : estudiantes) {
        std::cout << entrada.first << " - " << entrada.second.getNombre() << '\n';
    }
}

void SistemaMatriculas::listarAsignaturas() const {
    for (const auto& asignatura : asignaturas) {
        std::cout << asignatura.getCodigo() << " - " << asignatura.getNombre() << '\n';
    }
}

void SistemaMatriculas::estudiantesPorAsignatura(const std::string& codAsig) const {
    const Asignatura asignatura(codAsig, "");
    const auto it_grupo = matriculas.find(asignatura);
    if (it_grupo == matriculas.end() || it_grupo->second.empty()) {
        if (asignaturas.find(asignatura) == asignaturas.end()) {
            std::cout << "No existe una asignatura con código " << codAsig << ".\n";
        } else {
            std::cout << "No hay estudiantes matriculados en " << codAsig << ".\n";
        }
        return;
    }

    for (const auto& estudiante : it_grupo->second) {
        std::cout << estudiante.getId() << " - " << estudiante.getNombre() << '\n';
    }
}

bool SistemaMatriculas::crearCurso(const std::string& anio) {
    return cursos.emplace(anio, CursoAcademico(anio)).second;
}

bool SistemaMatriculas::calificarEstudiante(const std::string& anio, const std::string& idEst,
                                           const std::string& codAsig, double nota) {
    const auto it_curso = cursos.find(anio);
    const auto it_estudiante = estudiantes.find(idEst);
    if (it_curso == cursos.end() || it_estudiante == estudiantes.end()
        || !CursoAcademico::esNotaValida(nota)) {
        return false;
    }

    const auto it_grupo = matriculas.find(Asignatura(codAsig, ""));
    const Estudiante& estudiante = it_estudiante->second;
    if (it_grupo == matriculas.end() || it_grupo->second.count(estudiante) == 0) {
        return false;
    }

    CursoAcademico& curso = it_curso->second;
    curso.inscribir(estudiante, it_grupo->first);
    return curso.calificar(estudiante, it_grupo->first, nota);
}

bool SistemaMatriculas::otorgarMatriculasHonor(const std::string& anio, const std::string& codAsig,
                                             int k) const {
    const auto it_curso = cursos.find(anio);
    if (it_curso == cursos.end()) {
        return false;
    }

    it_curso->second.otorgarMatriculasHonor(Asignatura(codAsig, ""), k);
    return true;
}
