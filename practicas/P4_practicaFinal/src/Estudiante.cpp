#include "Estudiante.h"

Estudiante::Estudiante(const std::string& id, const std::string& nombre)
    : id(id), nombre(nombre) {}

std::string Estudiante::getId() const {
    return id;
}

std::string Estudiante::getNombre() const {
    return nombre;
}

bool Estudiante::operator<(const Estudiante& otro) const {
    return id < otro.id;
}

bool Estudiante::operator==(const Estudiante& otro) const {
    return id == otro.id;
}
