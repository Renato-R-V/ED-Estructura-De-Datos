#include "Asignatura.h"

Asignatura::Asignatura(const std::string& codigo, const std::string& nombre)
    : codigo(codigo), nombre(nombre) {}

std::string Asignatura::getCodigo() const {
    return codigo;
}

std::string Asignatura::getNombre() const {
    return nombre;
}

bool Asignatura::operator<(const Asignatura& otra) const {
    return codigo < otra.codigo;
}

bool Asignatura::operator==(const Asignatura& otra) const {
    return codigo == otra.codigo;
}
