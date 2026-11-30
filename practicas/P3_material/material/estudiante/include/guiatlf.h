/**
 * @file guiatlf.h
 * @brief Interfaz de Guia_Tlf y su iterador.
 * @author Renato Ramirez Vida
 */

#ifndef _GUIA_TLF_H
#define _GUIA_TLF_H
#include <map>
#include <iostream>
#include <iterator>
#include <string>
using namespace std;




/**
  * @brief Guía de contactos ordenados por nombre.
  * @details Un contacto es una pareja formada por el nombre y el teléfono.
  * @invariant Cada nombre está asociado a un único teléfono.
  * @note Se utilizó Codex para implementar con @c std::map los métodos de la guía
  *       y verificar el iterador y la lectura con los ficheros de ejemplo.
  * @author Rosa Rodríguez (interfaz original)
  * @author Renato Ramirez Vida (implementación)
  * @date Marzo 2012
  */

class Guia_Tlf{
  /**
  * @page repGuia_Tlf Rep del TDA Guia_Tlf
  *
  * @section invGuia_Tlf Invariante de la representación
  *
  * El mapa guarda una única entrada por nombre y ordena las entradas por esa clave.
  *
  * @section faGuia_Tlf Función de abstracción
  *
  * Un objeto de Guia_Tlf representa la secuencia de parejas (nombre, teléfono)
  * que se obtiene al recorrer @c datos.
  *
  */
private:
	/// Mapa que asocia cada nombre con su teléfono.
	map<string,string> datos;

public:

  /**
  @brief Accede al teléfono asociado al nombre.
  @param nombre Nombre al que se quiere acceder.
  @return Referencia al teléfono. Si el nombre es nuevo, se crea con teléfono vacío.
  */
  //si fuese un multimap no podriamos usar []. Ademas que deberiamos devolver p.e un vector con todos
  // los telefonos asociados a dicho nombre
string & operator[](const string &nombre);

  /**
  @brief Consulta el teléfono asociado a un nombre.
  @param nombre Nombre que se busca.
  @return Teléfono asociado o una cadena vacía si el nombre está ausente.
  */
string  gettelefono(const string & nombre);

  /**
  @brief Inserta un contacto.
  @param nombre Nombre del contacto.
  @param tlf Teléfono del contacto.
  @return Pareja con el iterador al contacto y un booleano que indica si es nuevo.
          Si el nombre ya existe, el iterador señala el contacto existente.
  */
pair<map<string,string>::iterator,bool>  insert(string nombre, string tlf);

  /**
  @brief Inserta una pareja de nombre y teléfono.
  @param p Nombre y teléfono del contacto.
  @return Pareja con el iterador al contacto y un booleano que indica si es nuevo.
          Si el nombre ya existe, el iterador señala el contacto existente.
  */
pair<map<string,string>::iterator,bool>  insert(pair<string,string> p);

  /**
  @brief Borra el contacto con el nombre indicado.
  @param nombre Nombre del contacto que se quiere borrar.
  */
void borrar(const string &nombre);

  /**
  @brief Borra el contacto si coinciden el nombre y el teléfono.
  @param nombre Nombre que se quiere borrar.
  @param tlf Teléfono que debe coincidir con el guardado.
  */
  //con map siempre hay uno con multimap puede existir mas de uno
void borrar(const string &nombre,const string &tlf);

  /**
  @brief Cuenta los contactos de la guía.
  @return Número de contactos guardados.
  */
int size()const{return datos.size();}

  /**
  @brief Comprueba si hay un contacto con el nombre indicado.
  @param nombre Nombre que se quiere consultar.
  @return 1 si el contacto existe, o 0 si está ausente.
  */
//al ser un map debe de ser 0 o 1. Si fuese un multimap podríamos tener mas de uno
unsigned int contabiliza(const string &nombre){return datos.count(nombre);}

  /**
  @brief Elimina todos los contactos de la guía.
  */
void clear(){datos.clear();}

  /**
  @brief Obtiene la unión de dos guías.
  @param g Guía que se combina con esta.
  @return Nueva guía con los nombres de ambas. Para los nombres comunes,
          se conserva el teléfono de esta guía.
  */
Guia_Tlf operator+(const Guia_Tlf & g);

  /**
  @brief Obtiene la diferencia de dos guías.
  @param g Guía cuyos contactos se excluyen por nombre.
  @return Nueva guía con los contactos de esta guía cuyos nombres están ausentes en g.
  */
Guia_Tlf operator-(const Guia_Tlf & g);

  /**
  @brief Obtiene los contactos hasta el nombre indicado, inclusive.
  @param nombre Nombre que marca el límite.
  @param tlf Teléfono del límite, conservado en la firma original. El corte se hace por nombre.
  @return Nueva guía con los contactos existentes hasta \a nombre.
  */
Guia_Tlf previos(const string &nombre,const string &tlf);

  /**
  @brief Obtiene la intersección de dos guías.
  @param g Guía con la que se comparan los nombres.
  @return Nueva guía con los nombres comunes y los teléfonos de esta guía.
  */
Guia_Tlf inter(const Guia_Tlf & g);

  /**
  @brief Modifica el teléfono si el nombre existe en la guía.
  @param nombre Nombre del contacto que se quiere modificar.
  @param newtlf Nuevo teléfono del contacto.
  */
void modi(const string &nombre, const string &newtlf);

  /**
  @brief Selecciona los contactos cuyo nombre comienza por un prefijo.
  @param c Prefijo de los nombres.
  @return Nueva guía con los contactos seleccionados. Un prefijo vacío selecciona todos.
  */
Guia_Tlf filtro(const string & c);

  /**
  @brief Escribe un contacto por línea, con un tabulador entre nombre y teléfono.
  @param os Flujo de salida.
  @param g Guía de teléfonos que se escribe.
  @return Referencia al flujo de salida.
  */
friend ostream & operator<<(ostream & os, Guia_Tlf & g);

  /**
  @brief Sustituye la guía por los contactos leídos en formato tabulado hasta fin de fichero.
  @param is Flujo de entrada.
  @param[out] g Guía que recibe los contactos leídos.
  @return Referencia al flujo de entrada.
  @note Una línea sin tabulador activa failbit y conserva la guía anterior.
  */
friend istream & operator>>(istream & is, Guia_Tlf & g);

  /**
  * @brief Recorre los contactos en orden de nombre.
  */
class iterator {
private:
    friend class Guia_Tlf;
    /// Posición del contacto en el mapa interno.
    map<string, string>::iterator itM;

    /**
     * @brief Construye un iterador a partir de una posición del mapa.
     * @param posicion Posición que se quiere recorrer.
     */
    iterator(map<string, string>::iterator posicion) : itM(posicion) {}

public:
    // Los alias indican a los algoritmos de la STL cómo se usa este iterador.
    /// Tipo de contacto almacenado.
    using value_type = map<string, string>::value_type;
    /// Tipo para expresar distancias entre posiciones.
    using difference_type = map<string, string>::difference_type;
    /// Referencia a un contacto.
    using reference = value_type&;
    /// Puntero a un contacto.
    using pointer = value_type*;
    /// Categoría para recorridos hacia delante.
    using iterator_category = forward_iterator_tag;

    /// @brief Construye un iterador sin posición asociada.
    iterator() : itM() {}

    /// @brief Accede a la pareja formada por el nombre y el teléfono.
    /// @pre El iterador apunta a un contacto de la guía.
    /// @return Referencia al contacto con nombre constante y teléfono modificable.
    reference operator*() const {
        return *itM;
    }

    /// @brief Permite acceder al nombre y al teléfono con ->.
    /// @pre El iterador apunta a un contacto de la guía.
    /// @return Puntero al contacto situado en la posición actual.
    pointer operator->() const {
        return &*itM;
    }

    /// @brief Avanza al siguiente contacto.
    /// @return Referencia a este iterador ya avanzado.
    iterator& operator++() {
        ++itM;
        return *this;
    }

    /// @brief Avanza al siguiente contacto.
    /// @return Copia del iterador antes del avance.
    iterator operator++(int) {
        iterator anterior(*this);
        ++(*this);
        return anterior;
    }

    /**
     * @brief Comprueba si dos iteradores apuntan a la misma posición.
     * @param otro Iterador con el que se compara.
     * @return true si las posiciones coinciden.
     */
    bool operator==(const iterator& otro) const {
        return itM == otro.itM;
    }

    /**
     * @brief Comprueba si dos iteradores apuntan a posiciones distintas.
     * @param otro Iterador con el que se compara.
     * @return true si las posiciones son distintas.
     */
    bool operator!=(const iterator& otro) const {
        return !(*this == otro);
    }
};

  /**
  * @brief Obtiene un iterador al primer contacto.
  * @return Iterador inicial, o @c end() si la guía está vacía.
  */
iterator  begin();

  /**
  * @brief Obtiene la posición posterior al último contacto.
  * @return Iterador de fin de la guía.
  */
iterator  end();




}; //del class Guia_Tlf
#endif

