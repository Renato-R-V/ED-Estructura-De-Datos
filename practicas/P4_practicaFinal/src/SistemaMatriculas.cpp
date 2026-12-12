#include "SistemaMatriculas.h"

#include <iostream>
#include <stdexcept>
#include <fstream>

SistemaMatriculas::SistemaMatriculas():
    estudiantes(),
    asignaturas(),
    matriculas() {}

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

std::set<Estudiante> SistemaMatriculas::estudiantesPorAsignatura(const std::string& codAsig) const{
    const auto it_asig = asignaturas.find(Asignatura(codAsig, ""));
    if (it_asig == asignaturas.end()) {
        throw std::out_of_range("No existe una asignatura con código " + codAsig);
    }
    const auto it_grupo = matriculas.find(*it_asig);
    if (it_grupo == matriculas.end()) {
        return std::set<Estudiante>();
    }
    return it_grupo->second;
}

std::size_t SistemaMatriculas::cargarEstudiantes(const std::string& rutaFichero) {
    std::ifstream f(rutaFichero);
    if (!f.is_open()) {
        throw std::runtime_error("No se pudo abrir: " + rutaFichero);
    }

    std::size_t total = 0;
    std::string id, nombre;
    while (std::getline(f, id, ';') && std::getline(f, nombre)) {
        if (altaEstudiante(id, nombre)) {
            ++total;
        }
    }
    return total;
}

std::size_t SistemaMatriculas::cargarAsignaturas(const std::string& rutaFichero) {
    std::ifstream f(rutaFichero);
    if (!f.is_open()) {
        throw std::runtime_error("No se pudo abrir: " + rutaFichero);
    }

    std::size_t total = 0;
    std::string codigo, nombre;
    while (std::getline(f, codigo, ';') && std::getline(f, nombre)) {
        if (crearAsignatura(codigo, nombre)) {
            ++total;
        }
    }
    return total;
}

std::size_t SistemaMatriculas::cargarMatriculas(const std::string& rutaFichero) {
    std::ifstream f(rutaFichero);
    if (!f.is_open()) {
        throw std::runtime_error("No se pudo abrir: " + rutaFichero);
    }

    std::size_t total = 0;
    std::string idEst, codAsig;
    while (std::getline(f, idEst, ';') && std::getline(f, codAsig)) {
        if (matricularEstudiante(idEst, codAsig)) {
            ++total;
        }
    }
    return total;
}