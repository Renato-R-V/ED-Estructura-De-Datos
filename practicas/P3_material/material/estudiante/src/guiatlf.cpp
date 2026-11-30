/**
 * @file guiatlf.cpp
 * @brief Implementación de la guía telefónica sobre un mapa.
 * @author Renato Ramirez Vida
 */

#include "guiatlf.h"

#include <algorithm>

string& Guia_Tlf::operator[](const string& nombre) {
    return datos[nombre];
}

string Guia_Tlf::gettelefono(const string& nombre) {
    const auto it = datos.find(nombre);
    if (it == datos.end())
        return {};

    return it->second;
}

pair<map<string, string>::iterator, bool> Guia_Tlf::insert(string nombre, string tlf) {
    return insert({nombre, tlf});
}

pair<map<string, string>::iterator, bool> Guia_Tlf::insert(pair<string, string> p) {
    return datos.insert(p);
}

void Guia_Tlf::borrar(const string& nombre) {
    datos.erase(nombre);
}

void Guia_Tlf::borrar(const string& nombre, const string& tlf) {
    const auto it = datos.find(nombre);
    if (it != datos.end() && it->second == tlf)
        datos.erase(it);
}

Guia_Tlf Guia_Tlf::operator+(const Guia_Tlf& g) {
    Guia_Tlf resultado(*this);
    resultado.datos.insert(g.datos.begin(), g.datos.end());
    return resultado;
}

Guia_Tlf Guia_Tlf::operator-(const Guia_Tlf& g) {
    Guia_Tlf resultado;
    std::set_difference(datos.begin(), datos.end(),
                        g.datos.begin(), g.datos.end(),
                        std::inserter(resultado.datos, resultado.datos.end()),
                        datos.value_comp());
    return resultado;
}

Guia_Tlf Guia_Tlf::previos(const string& nombre, const string&) {
    Guia_Tlf resultado;
    resultado.datos.insert(datos.begin(), datos.upper_bound(nombre));
    return resultado;
}

Guia_Tlf Guia_Tlf::inter(const Guia_Tlf& g) {
    Guia_Tlf resultado;
    std::set_intersection(datos.begin(), datos.end(),
                          g.datos.begin(), g.datos.end(),
                          std::inserter(resultado.datos, resultado.datos.end()),
                          datos.value_comp());
    return resultado;
}

void Guia_Tlf::modi(const string& nombre, const string& newtlf) {
    const auto it = datos.find(nombre);
    if (it != datos.end())
        it->second = newtlf;
}

Guia_Tlf Guia_Tlf::filtro(const string& c) {
    Guia_Tlf resultado;
    auto it = datos.lower_bound(c);
    while (it != datos.end() && it->first.compare(0, c.size(), c) == 0) {
        resultado.datos.insert(resultado.datos.end(), *it);
        ++it;
    }
    return resultado;
}

ostream& operator<<(ostream& os, Guia_Tlf& g) {
    for (const auto& contacto : g.datos)
        os << contacto.first << '\t' << contacto.second << '\n';

    return os;
}

istream& operator>>(istream& is, Guia_Tlf& g) {
    istream::sentry entrada(is, true);
    if (!entrada)
        return is;

    Guia_Tlf resultado;
    string linea;
    while (is.good() && is.peek() != char_traits<char>::eof() && getline(is, linea)) {
        if (!linea.empty() && linea.back() == '\r')
            linea.pop_back();

        const auto tabulador = linea.find('\t');
        if (tabulador == string::npos) {
            is.setstate(ios::failbit);
            return is;
        }

        resultado.insert(linea.substr(0, tabulador), linea.substr(tabulador + 1));
    }
    if (is)
        g.datos.swap(resultado.datos);

    return is;
}

Guia_Tlf::iterator Guia_Tlf::begin() {
    return iterator(datos.begin());
}

Guia_Tlf::iterator Guia_Tlf::end() {
    return iterator(datos.end());
}
