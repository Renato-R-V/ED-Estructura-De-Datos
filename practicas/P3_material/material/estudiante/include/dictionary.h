/**
 * @file dictionary.h
 * @brief Interfaz de Dictionary y sus iteradores.
 * @author Renato Ramirez Vida
 */

#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <iosfwd>
#include <set>
#include <string>
#include <vector>

/**
 * @brief Diccionario de palabras sin definiciones asociadas.
 * @details Almacena palabras que pueden cargarse desde un fichero de texto.
 * @invariant El conjunto conserva las palabras únicas en el orden de @c std::string.
 * @author Renato Ramirez Vida
 * @note Se utilizó Codex para completar las operaciones del conjunto,
 *       corregir los iteradores y probar la lectura con los ficheros de la práctica.
 */
class Dictionary{
private:
  /// Conjunto ordenado de palabras.
  std::set<std::string> words;
public:

  /**
   * @brief Constructor por defecto
   *
   * Crea un Dictionary vacío
   */
  Dictionary();

  /**
   * @brief Constructor de copia
   *
   * Crea un Dictionary con el mismo contenido que el que se pasa como argumento
   *
   * @param other Dictionary que se quiere copiar
   */
  Dictionary(const Dictionary& other);

  /**
   * @brief Destructor
   *
   * Libera el conjunto de palabras.
   */
  ~Dictionary();

  /**
   *  \brief Limpia el Dictionary
   *
   *  Elimina todas las palabras contenidas en el conjunto
   */
  void clear();

  /**
   * @brief Tamaño del diccionario
   *
   * @return Número de palabras guardadas en el diccionario
   */
  unsigned int size()const;

  /**
   * @brief Devuelve las palabras en el diccionario con una longitud dada
   * @param length Longitud en bytes de las palabras buscadas.
   * @return Vector de palabras con la longitud deseada en orden alfabético.
   */
  std::vector<std::string> wordsOfLength(int length);

  /**
   * @brief Comprueba si una palabra está en el diccionario.
   *
   * @param val Palabra que se quiere buscar.
   * @return Booleano indicando si la palabra existe o no en el diccionario
   */
  bool exists(const std::string& val) const { return words.count(val) > 0; }

  /**
   * @brief Cuenta las apariciones de un carácter en todas las palabras.
   * @param c Carácter de un byte que se busca.
   * @return Número total de apariciones.
   */
  int getOccurrences(const char c);

  /**
   * @brief Incorpora las palabras de otro diccionario al conjunto actual.
   * @param dic Diccionario del que se copian las palabras.
   */
  void anade(const Dictionary &dic);

  /**
   * @brief Comprueba si el diccionario está vacío.
   * @return true si el diccionario está vacío, false en caso contrario
   */
  bool empty()const{return words.empty();}

  /**
   * @brief Elimina una palabra del diccionario
   *
   * @param val Palabra a borrar del diccionario
   *
   * @return Booleano que indica si la palabra se ha borrado del diccionario
   */
  bool erase(const std::string& val) { return words.erase(val) > 0; }

  /**
   * @brief Inserta una palabra en el diccionario
   *
   * @param val Palabra que se quiere insertar.
   * @return Booleano que indica si la inserción ha tenido éxito. Una palabra se inserta
   * con éxito si no existía previamente en el diccionario
   */
  bool insert(const std::string& val);


  /**
   * @brief Sustituye las palabras por una copia de otro diccionario.
   * @param dic Diccionario de origen.
   * @return Referencia a este diccionario.
   */
  Dictionary& operator=(const Dictionary &dic);

  /**
   * @brief Sobrecarga del operador de entrada
   *
   * Reemplaza el contenido con las palabras separadas por espacios en blanco
   * que se leen hasta el final del flujo.
   *
   * @param is Flujo de entrada
   * @param dic Diccionario a rellenar
   * @return Flujo de entrada para poder encadenar el operador
   */
  friend std::istream& operator>>(std::istream& is, Dictionary& dic);

  /**
   * @brief Sobrecarga del operador de salida
   *
   * Escribe una palabra por línea en orden alfabético.
   *
   * @param os Flujo de salida, donde imprimir el diccionario
   * @param dic Diccionario a imprimir
   * @return Flujo de salida, para poder encadenar el operador
   */
  friend std::ostream& operator<<(std::ostream& os, const Dictionary& dic);

  /// @brief Permite recorrer las palabras en ambos sentidos.
  class iterator {
  private:
    /// Posición en el conjunto de palabras.
    std::set<std::string>::iterator it;

  public:
    /// Construye un iterador sin posición asociada.
    iterator() : it() {}

    /**
     * @brief Construye un iterador a partir de una posición del conjunto.
     * @param otro Posición que se quiere recorrer.
     */
    iterator(const std::set<std::string>::iterator& otro) : it(otro) {}

    /**
     * @brief Asigna una posición del conjunto.
     * @param otro Posición que se asigna.
     * @return Referencia a este iterador.
     */
    iterator& operator=(const std::set<std::string>::iterator& otro) {
      it = otro;
      return *this;
    }

    /// @brief Accede a la palabra en la posición actual.
    /// @pre El iterador apunta a una palabra del conjunto.
    /// @return Referencia de solo lectura a la palabra.
    const std::string& operator*() const { return *it; }

    /// @brief Avanza al siguiente elemento.
    /// @return Referencia a este iterador ya avanzado.
    iterator& operator++() {
      ++it;
      return *this;
    }

    /// @brief Retrocede al elemento anterior.
    /// @pre Hay una palabra antes de la posición actual.
    /// @return Referencia a este iterador ya desplazado.
    iterator& operator--() {
      --it;
      return *this;
    }

    /// @brief Avanza al siguiente elemento.
    /// @return Copia del iterador antes del avance.
    iterator operator++(int) {
      iterator anterior(*this);
      ++(*this);
      return anterior;
    }

    /// @brief Retrocede al elemento anterior.
    /// @pre Hay una palabra antes de la posición actual.
    /// @return Copia del iterador antes del retroceso.
    iterator operator--(int) {
      iterator anterior(*this);
      --(*this);
      return anterior;
    }

    /// @brief Comprueba si las posiciones son distintas.
    /// @param otro Iterador con el que se compara.
    /// @return true si las posiciones son distintas.
    bool operator!=(const iterator& otro) const { return it != otro.it; }

    /// @brief Comprueba si las posiciones coinciden.
    /// @param otro Iterador con el que se compara.
    /// @return true si las posiciones coinciden.
    bool operator==(const iterator& otro) const { return it == otro.it; }
  };

  /**
   * @brief Permite recorrer un diccionario constante en ambos sentidos.
   */
  class const_iterator {
  private:
    /// Posición de solo lectura en el conjunto de palabras.
    std::set<std::string>::const_iterator const_it;

  public:
    /// Construye un iterador sin posición asociada.
    const_iterator() : const_it() {}

    /**
     * @brief Construye un iterador a partir de una posición del conjunto.
     * @param otro Posición que se quiere recorrer.
     */
    const_iterator(const std::set<std::string>::const_iterator& otro) : const_it(otro) {}

    /**
     * @brief Asigna una posición del conjunto.
     * @param otro Posición que se asigna.
     * @return Referencia a este iterador.
     */
    const_iterator& operator=(const std::set<std::string>::const_iterator& otro) {
      const_it = otro;
      return *this;
    }

    /// @brief Accede a la palabra en la posición actual.
    /// @pre El iterador apunta a una palabra del conjunto.
    /// @return Referencia de solo lectura a la palabra.
    const std::string& operator*() const { return *const_it; }

    /// @brief Avanza al siguiente elemento.
    /// @return Referencia a este iterador ya avanzado.
    const_iterator& operator++() {
      ++const_it;
      return *this;
    }

    /// @brief Retrocede al elemento anterior.
    /// @pre Hay una palabra antes de la posición actual.
    /// @return Referencia a este iterador ya desplazado.
    const_iterator& operator--() {
      --const_it;
      return *this;
    }

    /// @brief Avanza al siguiente elemento.
    /// @return Copia del iterador antes del avance.
    const_iterator operator++(int) {
      const_iterator anterior(*this);
      ++(*this);
      return anterior;
    }

    /// @brief Retrocede al elemento anterior.
    /// @pre Hay una palabra antes de la posición actual.
    /// @return Copia del iterador antes del retroceso.
    const_iterator operator--(int) {
      const_iterator anterior(*this);
      --(*this);
      return anterior;
    }

    /// @brief Comprueba si las posiciones son distintas.
    /// @param otro Iterador con el que se compara.
    /// @return true si las posiciones son distintas.
    bool operator!=(const const_iterator& otro) const { return const_it != otro.const_it; }

    /// @brief Comprueba si las posiciones coinciden.
    /// @param otro Iterador con el que se compara.
    /// @return true si las posiciones coinciden.
    bool operator==(const const_iterator& otro) const { return const_it == otro.const_it; }
  };

  /// @brief Obtiene el iterador a la primera palabra.
  /// @return Iterador inicial, o @c end() si el diccionario está vacío.
  iterator begin() { return iterator(words.begin()); }

  /// @brief Obtiene la posición posterior a la última palabra.
  /// @return Iterador de fin del diccionario.
  iterator end() { return iterator(words.end()); }

  /// @brief Obtiene el iterador constante a la primera palabra.
  /// @return Iterador constante inicial, o @c end() si el diccionario está vacío.
  const_iterator begin() const { return const_iterator(words.begin()); }

  /// @brief Obtiene la posición constante posterior a la última palabra.
  /// @return Iterador constante de fin del diccionario.
  const_iterator end() const { return const_iterator(words.end()); }

};

#endif
