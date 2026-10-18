#include "diccionario.h"

template <class T, class U>
void Diccionario<T, U>::Copiar(const Diccionario<T, U>& D) {
}

template <class T, class U>
void Diccionario<T, U>::Borrar() {
}

template <class T, class U>
Diccionario<T, U>::Diccionario() {
}

template <class T, class U>
Diccionario<T, U>::Diccionario(const Diccionario<T, U>& D) {
}

template <class T, class U>
Diccionario<T, U>::~Diccionario() {
}

template <class T, class U>
Diccionario<T, U>& Diccionario<T, U>::operator=(const Diccionario<T, U>& D) {
}

template <class T, class U>
bool Diccionario<T, U>::Esta_Clave(const T& p,
                                  typename Diccionario<T, U>::iterator& it_out) {
}

template <class T, class U>
void Diccionario<T, U>::Insertar(const T& clave, const list<U>& info) {
}

template <class T, class U>
void Diccionario<T, U>::AddSignificado_Palabra(const U& s, const T& p) {
}

template <class T, class U>
list<U> Diccionario<T, U>::getInfo_Asoc(const T& p) {
}

template <class T, class U>
int Diccionario<T, U>::size() const {
}

template <class T, class U>
bool Diccionario<T, U>::Borrar(const T& c) {
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::union_d(const Diccionario<T, U>& D) {
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::diferencia(const Diccionario<T, U>& D) {
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::interseccion(const Diccionario<T, U>& D) {
}

template <class T, class U>
Diccionario<T, U> Diccionario<T, U>::Devolver_rango(const T& i, const T& f) {
}

template <class T, class U>
typename Diccionario<T, U>::iterator Diccionario<T, U>::begin() {
}

template <class T, class U>
typename Diccionario<T, U>::iterator Diccionario<T, U>::end() {
}

template <class T, class U>
typename Diccionario<T, U>::const_iterator Diccionario<T, U>::begin() const {
}

template <class T, class U>
typename Diccionario<T, U>::const_iterator Diccionario<T, U>::end() const {
}
