/**
 * @file diccionario.h
 * @brief Interfaz de Diccionario y sus iteradores.
 * @author Renato Ramirez Vida
 */

#ifndef _DICCIONARIO_H
#define _DICCIONARIO_H


#include <iostream>
#include <string>
#include <list>

using namespace std;

/**
 * @brief Registro formado por una clave y su información asociada.
 * @tparam T Tipo de clave.
 * @tparam U Tipo de cada elemento de información.
 */
template <class T, class U>
struct data {
    T clave;                ///< Clave del registro.
    list<U> info_asoci;     ///< Información asociada a la clave.
};

/**
 * @brief Compara dos registros por sus claves.
 * @tparam T Tipo de clave.
 * @tparam U Tipo de información asociada.
 * @param d1 Primer registro.
 * @param d2 Segundo registro.
 * @return true si la clave de d1 es menor que la de d2.
 */
template <class T, class U>
bool operator<(const data<T, U> &d1, const data<T, U> &d2) {
    if (d1.clave < d2.clave)
        return true;
    return false;
}

/**
 * @brief Diccionario ordenado de claves con listas de información asociada.
 * @tparam T Tipo de clave con un orden coherente con su igualdad.
 * @tparam U Tipo de cada elemento de información.
 * @invariant Las claves están ordenadas y cada una ocupa un solo registro.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para implementar y verificar los iteradores y las
 *       operaciones entre diccionarios a partir de la lista ordenada.
 */
template <class T, class U>
class Diccionario {
private:
    /// Registros del diccionario, ordenados por clave.
    list<data<T, U> > datos;

    /**
     * @brief Copia los registros de otro diccionario.
     * @param D Diccionario de origen.
     */
    void Copiar(const Diccionario<T, U>& D);

    /// @brief Elimina todos los registros.
    void Borrar();

public:
    /// @brief Construye un diccionario vacío.
    Diccionario();

    /**
     * @brief Construye una copia de otro diccionario.
     * @param D Diccionario que se copia.
     */
    Diccionario(const Diccionario &D);

    /// @brief Destruye el diccionario.
    ~Diccionario();

    /**
     * @brief Reemplaza el contenido por una copia de otro diccionario.
     * @param D Diccionario que se asigna.
     * @return Referencia a este diccionario.
     */
    Diccionario<T, U> & operator=(const Diccionario<T, U> &D);

    /**
     * @brief Iterador de lectura sobre los registros del diccionario.
     *
     * Envuelve la posición de un registro y permite avanzar y comparar
     * posiciones.
     */
    class iterator{
    private:
        /// Posición en la lista interna.
        typename list<data<T, U>>::iterator itL;

        friend class Diccionario<T, U>;

        /**
         * @brief Construye un iterador desde una posición de la lista interna.
         * @param itL_otro Posición que se quiere recorrer.
         */
        iterator(typename list<data<T, U>>::iterator itL_otro) : itL(itL_otro) {}

    public:
        /// @brief Construye un iterador sin posición asociada.
        iterator() : itL() {}

        /**
         * @brief Comprueba si dos iteradores señalan posiciones distintas.
         * @param otro Iterador que se compara.
         * @return true si las posiciones son distintas.
         */
        bool operator!=(const iterator& otro) const {
            return !(*this == otro);
        }

        /**
         * @brief Comprueba si dos iteradores señalan la misma posición.
         * @param otro Iterador que se compara.
         * @return true si las posiciones coinciden.
         */
        bool operator==(const iterator& otro) const {
            return itL == otro.itL;
        }

        /**
         * @brief Accede al registro señalado.
         * @pre El iterador apunta a un registro válido.
         * @return Referencia constante al registro.
         */
        const data<T, U>& operator*() const {
            return *itL;
        }

        /**
         * @brief Avanza al siguiente registro.
         * @return Referencia a este iterador ya avanzado.
         */
        iterator& operator++() {
            ++itL;
            return *this;
        }
    };

    /**
     * @brief Iterador de solo lectura sobre los registros del diccionario.
     */
    class const_iterator{
    private:
        /// Posición de solo lectura en la lista interna.
        typename list<data<T, U>>::const_iterator itL;

        friend class Diccionario<T, U>;

        /**
         * @brief Construye un iterador constante desde una posición interna.
         * @param itL_otro Posición que se quiere recorrer.
         */
        const_iterator(typename list<data<T, U>>::const_iterator itL_otro)
            : itL(itL_otro) {}

    public:
        /// @brief Construye un iterador constante sin posición asociada.
        const_iterator() : itL() {}

        /**
         * @brief Comprueba si dos iteradores constantes señalan posiciones distintas.
         * @param otro Iterador que se compara.
         * @return true si las posiciones son distintas.
         */
        bool operator!=(const const_iterator& otro) const {
            return !(*this == otro);
        }

        /**
         * @brief Comprueba si dos iteradores constantes señalan la misma posición.
         * @param otro Iterador que se compara.
         * @return true si las posiciones coinciden.
         */
        bool operator==(const const_iterator& otro) const {
            return itL == otro.itL;
        }

        /**
         * @brief Accede al registro señalado sin permitir modificarlo.
         * @pre El iterador apunta a un registro válido.
         * @return Referencia constante al registro.
         */
        const data<T, U>& operator*() const {
            return *itL;
        }

        /**
         * @brief Avanza al siguiente registro.
         * @return Referencia a este iterador ya avanzado.
         */
        const_iterator& operator++() {
            ++itL;
            return *this;
        }
    };

    /**
     * @brief Busca una clave y determina su posición ordenada.
     * @param p Clave que se busca.
     * @param[out] it_out Recibe la posición de la clave o el punto de inserción.
     *                    Recibe @c end() si la posición está tras la última clave.
     * @return true si la clave existe, o false en caso contrario.
     */
    bool Esta_Clave(const T &p, typename Diccionario<T,U>::iterator &it_out);

    /**
     * @brief Inserta una clave nueva con su información asociada.
     * @param clave Clave que se inserta.
     * @param info Información asociada.
     *
     * Si la clave ya existe, el diccionario no cambia.
     */
    void Insertar(const T& clave, const list<U> &info);

    /**
     * @brief Añade información a una clave, creando la clave si hace falta.
     * @param s Información que se añade.
     * @param p Clave asociada.
     */
    void AddSignificado_Palabra(const U & s, const T &p);

    /**
     * @brief Obtiene la información asociada a una clave.
     * @param p Clave que se consulta.
     * @return Lista asociada, o una lista vacía si la clave no existe.
     */
    list<U> getInfo_Asoc(const T & p);

    /**
     * @brief Obtiene el número de claves del diccionario.
     * @return Número de registros.
     */
    int size()const;

    /**
     * @brief Elimina una clave del diccionario.
     * @param c Clave que se elimina.
     * @return true si se eliminó la clave, o false si estaba ausente.
     */
    bool Borrar(const T & c);

    /**
     * @brief Calcula la unión con otro diccionario.
     * @param D Diccionario que se combina con este.
     * @return Nuevo diccionario con las claves de ambos y sus informaciones
     *         combinadas para las claves comunes, sin significados repetidos.
     */
    Diccionario union_d(const Diccionario & D);

    /**
     * @brief Calcula la diferencia entre este diccionario y otro.
     * @param D Diccionario cuyas claves se eliminan del resultado.
     * @return Copia de este diccionario sin las claves presentes en D.
     */
    Diccionario diferencia(const Diccionario &D);

    /**
     * @brief Calcula la intersección con otro diccionario.
     * @param D Diccionario con el que se intersecta.
     * @return Nuevo diccionario con las claves comunes y la información de este.
     */
    Diccionario interseccion(const Diccionario & D);

    /**
     * @brief Obtiene las claves pertenecientes al intervalo [i, f).
     * @param i Límite inferior, incluido.
     * @param f Límite superior, excluido.
     * @return Nuevo diccionario con los registros del intervalo.
     */
    Diccionario Devolver_rango(const T &i, const T & f);

    /**
     * @brief Obtiene un iterador al primer registro.
     * @return Iterador de lectura al inicio.
     */
    iterator begin();

    /**
     * @brief Obtiene el iterador posterior al último registro.
     * @return Iterador de lectura al final.
     */
    iterator end();

    /**
     * @brief Obtiene un iterador constante al primer registro.
     * @return Iterador constante al inicio.
     */
    const_iterator begin() const;

    /**
     * @brief Obtiene el iterador constante posterior al último registro.
     * @return Iterador constante al final.
     */
    const_iterator end() const;

};

// Las definiciones de la plantilla deben estar visibles al instanciarla.
#include "../src/diccionario.cpp"

#endif
