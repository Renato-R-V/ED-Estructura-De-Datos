/**
 * @file diccionario.cpp
 * @brief Implementación del diccionario de claves y significados sobre una lista.
 * @author Renato Ramirez Vida
 */

#ifndef DICCIONARIO_CPP_INCLUDED
#define DICCIONARIO_CPP_INCLUDED

#include "../include/diccionario.h"
#include <algorithm>
#include <iterator>

template <class T, class U>
void Diccionario<T, U>::Copiar(const Diccionario<T, U>& D) {
    // como list ya tiene hecho el operator= por mi
    this->datos = D.datos;
}

template <class T, class U>
void Diccionario<T, U>::Borrar() {
    this->datos.clear();
}

template <class T, class U>
Diccionario<T, U>::Diccionario() : datos() {}

template <class T, class U>
Diccionario<T, U>::Diccionario(const Diccionario<T, U>& D) : datos(D.datos) {}

template <class T, class U>
Diccionario<T, U>::~Diccionario() {
    this->datos.clear();
    // el compilador ya hace datos.~list() por mi al salir
}

template <class T, class U>
Diccionario<T, U>& Diccionario<T, U>::operator=(const Diccionario<T, U>& D) {
    this->datos = D.datos;
    return *this;
}

//-----------------

//es como para poder hacer un equivalente a itD = find(clave)
template <class T, class U>
bool Diccionario<T, U>::Esta_Clave(const T& p, typename Diccionario<T, U>::iterator& it_out) {
    typename Diccionario<T, U>::iterator it;
    for( it = begin() ; it != end() ; ++it){
        if( p == (*it).clave ){
            it_out = it;
            return true;
        }
        if( p < (*it).clave ){
            it_out = it;
            return false;
        }
    }
    // caso de vacio
    it_out = end();
    return false;
}

template <class T, class U>
void Diccionario<T, U>::Insertar(const T& clave, const list<U>& info) {
    typename Diccionario<T, U>::iterator itD;

    if (Esta_Clave(clave, itD))
        return; // ya esta la palabra, no se añade

    data<T, U> dato{clave, info};
    datos.insert(itD.itL, dato);
}

template <class T, class U>
void Diccionario<T, U>::AddSignificado_Palabra(const U& s, const T& p) {
    typename Diccionario<T, U>::iterator itD;
    if (Esta_Clave(p, itD)) {
        itD.itL->info_asoci.push_back(s);
    } else {
        datos.insert(itD.itL, data<T, U>{p, {s}});
    }
}

template <class T, class U>
list<U> Diccionario<T, U>::getInfo_Asoc(const T& p) {
    iterator itD;
    if (Esta_Clave(p, itD))
        return (*itD).info_asoci;

    return {};
}

template <class T, class U>
int Diccionario<T, U>::size() const {
    return datos.size();
}

template <class T, class U>
bool Diccionario<T, U>::Borrar(const T& c) {
    iterator itD;
    if (!Esta_Clave(c, itD))
        return false;

    datos.erase(itD.itL);
    return true;
}

// como se trata de unificar definiciones (no las claves)
// no pude usar std::set_union porque usa las claves para unificar
template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::union_d(const Diccionario<T, U>& D) {
    Diccionario resultado(*this);
    for (const data<T, U>& registro : D.datos) {
        iterator itD;

        if (resultado.Esta_Clave(registro.clave, itD)) {
            list<U>& significados = itD.itL->info_asoci;
            significados.insert(significados.end(), registro.info_asoci.begin(),
                                registro.info_asoci.end());

            list<U> sin_repetir;
            for (const U& significado : significados) {
                const auto encontrado = std::find(sin_repetir.begin(), sin_repetir.end(), significado);
                if (encontrado == sin_repetir.end())
                    sin_repetir.push_back(significado);
            }
            significados.swap(sin_repetir);
        } else {
            resultado.datos.insert(itD.itL, registro);
        }
    }
    return resultado;
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::diferencia(const Diccionario<T, U>& D) {
    Diccionario resultado;
    std::set_difference(datos.begin(), datos.end(),
                        D.datos.begin(), D.datos.end(),
                        std::back_inserter(resultado.datos));
    return resultado;
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::interseccion(const Diccionario<T, U>& D) {
    Diccionario resultado;
    std::set_intersection(datos.begin(), datos.end(),
                          D.datos.begin(), D.datos.end(),
                          std::back_inserter(resultado.datos));
    return resultado;
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::Devolver_rango(const T& i, const T& f) {
    Diccionario resultado;
    iterator itD;
    Esta_Clave(i, itD);
    for (; itD != end() && (*itD).clave < f; ++itD)
        resultado.datos.push_back(*itD);

    return resultado;
}

template <class T, class U>
typename Diccionario<T, U>::iterator Diccionario<T, U>::begin() {
    return typename Diccionario<T, U>::iterator(datos.begin());
}

template <class T, class U>
typename Diccionario<T, U>::iterator Diccionario<T, U>::end() {
    return typename Diccionario<T, U>::iterator(datos.end());
}

template <class T, class U>
typename Diccionario<T, U>::const_iterator Diccionario<T, U>::begin() const {
    return typename Diccionario<T, U>::const_iterator(datos.begin());
}

template <class T, class U>
typename Diccionario<T, U>::const_iterator Diccionario<T, U>::end() const {
    return typename Diccionario<T, U>::const_iterator(datos.end());
}

#endif
