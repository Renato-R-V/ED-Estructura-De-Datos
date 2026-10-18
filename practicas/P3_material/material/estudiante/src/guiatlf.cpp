#include "guiatlf.h"

string& Guia_Tlf::operator[](const string& nombre) {
}

string Guia_Tlf::gettelefono(const string& nombre) {
}

pair<map<string, string>::iterator, bool> Guia_Tlf::insert(string nombre, string tlf) {
}

pair<map<string, string>::iterator, bool> Guia_Tlf::insert(pair<string, string> p) {
}

void Guia_Tlf::borrar(const string& nombre) {
}

void Guia_Tlf::borrar(const string& nombre, const string& tlf) {
}

Guia_Tlf Guia_Tlf::operator+(const Guia_Tlf& g) {
}

Guia_Tlf Guia_Tlf::operator-(const Guia_Tlf& g) {
}

Guia_Tlf Guia_Tlf::previos(const string& nombre, const string& tlf) {
}

Guia_Tlf Guia_Tlf::inter(const Guia_Tlf& g) {
}

void Guia_Tlf::modi(const string& nombre, const string& newtlf) {
}

Guia_Tlf Guia_Tlf::filtro(const string& c) {
}

ostream& operator<<(ostream& os, Guia_Tlf& g) {
}

istream& operator>>(istream& is, Guia_Tlf& g) {
}

Guia_Tlf::iterator Guia_Tlf::begin() {
}

Guia_Tlf::iterator Guia_Tlf::end() {
}
