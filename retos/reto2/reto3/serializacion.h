/**
 * @file serializacion.h
 * @brief Lectura y escritura de árboles binarios en preorden.
 * @author Renato Ramirez Vida
 */

#ifndef RETO3_SERIALIZACION_H
#define RETO3_SERIALIZACION_H

#include "bintree.h"

#include <cctype>
#include <cstddef>
#include <iomanip>
#include <istream>
#include <limits>
#include <locale>
#include <memory>
#include <ostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace serializacion_arbol {

enum class Tipo { dato, nulos, perfecto, hoja_derecha, cadena_derecha, fin, error };

struct Token {
    Tipo tipo;
    std::string texto;
    std::size_t cantidad;
};

inline Tipo tipo_de(const std::string& texto) {
    if (texto == "x" || texto == "#" || texto == "y" || texto == "z")
        return Tipo::nulos;
    if (texto == "c")
        return Tipo::perfecto;
    if (texto == "d")
        return Tipo::hoja_derecha;
    if (texto.size() >= 2 && texto[1] == '(') {
        if (texto[0] == 'X')
            return Tipo::nulos;
        if (texto[0] == 'P')
            return Tipo::perfecto;
        if (texto[0] == 'R')
            return Tipo::cadena_derecha;
    }
    return Tipo::dato;
}

inline bool leer_cantidad(const std::string& texto, std::size_t& cantidad) {
    if (texto.size() < 4 || texto.back() != ')')
        return false;

    cantidad = 0;
    for (std::size_t i = 2; i + 1 < texto.size(); ++i) {
        const char cifra = texto[i];
        if (cifra < '0' || cifra > '9')
            return false;
        const auto digito = static_cast<std::size_t>(cifra - '0');
        if (cantidad > (std::numeric_limits<std::size_t>::max() - digito) / 10)
            return false;
        cantidad = cantidad * 10 + digito;
    }
    return true;
}

inline Token siguiente(std::istream& entrada) {
    if (entrada.fail())
        return {Tipo::error, {}, 0};
    if (!entrada.eof())
        entrada >> std::ws;
    if (entrada.fail())
        return {Tipo::error, {}, 0};
    if (entrada.eof())
        return {Tipo::fin, {}, 0};

    std::string texto;
    if (entrada.peek() == '"') {
        if (!(entrada >> std::quoted(texto)))
            return {Tipo::error, {}, 0};
        const int despues = entrada.peek();
        if (entrada.fail() || (despues != std::char_traits<char>::eof()
                               && !std::isspace(static_cast<unsigned char>(despues))))
            return {Tipo::error, {}, 0};
        return {Tipo::dato, texto, 0};
    }

    if (!(entrada >> texto))
        return {Tipo::error, {}, 0};

    const Tipo tipo = tipo_de(texto);
    if (tipo == Tipo::dato || tipo == Tipo::hoja_derecha)
        return {tipo, texto, 0};
    if (texto == "x" || texto == "#")
        return {tipo, {}, 1};
    if (texto == "y" || texto == "z")
        return {tipo, {}, texto == "y" ? 2u : 3u};
    if (texto == "c")
        return {tipo, {}, 1};

    std::size_t cantidad;
    if (!leer_cantidad(texto, cantidad) || (cantidad == 0 && tipo != Tipo::perfecto))
        return {Tipo::error, {}, 0};
    return {tipo, {}, cantidad};
}

template <class T>
bool convertir(const std::string& texto, T& valor) {
    std::istringstream campo(texto);
    campo.imbue(std::locale::classic());
    if (!(campo >> valor))
        return false;
    if (!campo.eof())
        campo >> std::ws;
    return campo.eof() && !campo.fail();
}

inline bool convertir(const std::string& texto, std::string& valor) {
    valor = texto;
    return true;
}

inline bool convertir(const std::string& texto, char& valor) {
    if (texto.size() != 1)
        return false;
    valor = texto.front();
    return true;
}

template <class T>
class Escritor {
    typedef typename bintree<T>::node Nodo;

    std::ostream& salida;
    std::unordered_map<const T*, int> perfectos;
    std::size_t nulos;
    bool primer_token;

    // -1 representa un árbol vacío y -2 un subárbol que no es perfecto.
    int catalogar_perfectos(Nodo nodo) {
        if (nodo.null())
            return -1;

        const int izquierda = catalogar_perfectos(nodo.left());
        const int derecha = catalogar_perfectos(nodo.right());
        if (izquierda != derecha || izquierda == -2)
            return -2;

        const int altura = izquierda + 1;
        if (altura > 0)
            perfectos.emplace(std::addressof(*nodo), altura);
        return altura;
    }

    void separar() {
        if (!primer_token)
            salida.put(' ');
        primer_token = false;
    }

    void escribir_control(const std::string& texto) {
        separar();
        salida << texto;
    }

    void escribir_etiqueta(const T& valor) {
        std::ostringstream campo;
        campo.imbue(std::locale::classic());
        if (std::numeric_limits<T>::max_digits10 > 0)
            campo.precision(std::numeric_limits<T>::max_digits10);
        if (!(campo << valor)) {
            salida.setstate(std::ios::failbit);
            return;
        }

        const std::string texto = campo.str();
        separar();
        if (texto.empty() || texto.find_first_of("\" \t\r\n\v\f") != std::string::npos
            || tipo_de(texto) != Tipo::dato)
            salida << std::quoted(texto);
        else
            salida << texto;
    }

    void escribir_nulos() {
        if (nulos == 1)
            escribir_control("x");
        else if (nulos == 2)
            escribir_control("y");
        else if (nulos == 3)
            escribir_control("z");
        else if (nulos > 3)
            escribir_control("X(" + std::to_string(nulos) + ")");
        nulos = 0;
    }

    void escribir_etiquetas_preorden(Nodo nodo) {
        if (!nodo.null()) {
            escribir_etiqueta(*nodo);
            escribir_etiquetas_preorden(nodo.left());
            escribir_etiquetas_preorden(nodo.right());
        }
    }

    void escribir_subarbol(Nodo nodo) {
        if (nodo.null()) {
            ++nulos;
            return;
        }

        escribir_nulos();
        const auto perfecto = perfectos.find(std::addressof(*nodo));
        if (perfecto != perfectos.end()) {
            const int altura = perfecto->second;
            escribir_control(altura == 1 ? "c" : "P(" + std::to_string(altura) + ")");
            escribir_etiquetas_preorden(nodo);
            return;
        }

        Nodo siguiente_nodo = nodo;
        std::size_t cadena = 0;
        while (siguiente_nodo.left().null() && !siguiente_nodo.right().null()) {
            ++cadena;
            siguiente_nodo = siguiente_nodo.right();
        }

        if (cadena >= 2) {
            escribir_control("R(" + std::to_string(cadena) + ")");
            for (std::size_t i = 0; i < cadena; ++i) {
                escribir_etiqueta(*nodo);
                nodo = nodo.right();
            }
            escribir_subarbol(siguiente_nodo);
        } else if (cadena == 1 && siguiente_nodo.left().null() && siguiente_nodo.right().null()) {
            escribir_control("d");
            escribir_etiqueta(*nodo);
            escribir_etiqueta(*siguiente_nodo);
        } else {
            escribir_etiqueta(*nodo);
            escribir_subarbol(nodo.left());
            escribir_subarbol(nodo.right());
        }
    }

    void escribir_clasico(Nodo nodo) {
        if (nodo.null()) {
            escribir_control("x");
        } else {
            escribir_etiqueta(*nodo);
            escribir_clasico(nodo.left());
            escribir_clasico(nodo.right());
        }
    }

public:
    Escritor(std::ostream& flujo) : salida(flujo), perfectos(), nulos(0), primer_token(true) {}

    void escribir(Nodo raiz, bool compacto) {
        if (compacto) {
            catalogar_perfectos(raiz);
            escribir_subarbol(raiz);
            // Los nulos pendientes pertenecen a la racha final y se deducen del EOF.
        } else {
            escribir_clasico(raiz);
        }
        if (!primer_token)
            salida.put('\n');
    }
};

template <class T>
class Lector {
    typedef typename bintree<T>::node Nodo;

    struct Hueco {
        Nodo padre;
        bool izquierdo;
    };

    std::istream& entrada;
    bintree<T> reconstruido;
    std::vector<Hueco> pendientes;

    Nodo colocar(const Hueco& hueco, const T& valor) {
        if (hueco.padre.null()) {
            reconstruido = bintree<T>(valor);
            return reconstruido.root();
        }
        if (hueco.izquierdo) {
            reconstruido.insert_left(hueco.padre, valor);
            return hueco.padre.left();
        }
        reconstruido.insert_right(hueco.padre, valor);
        return hueco.padre.right();
    }

    bool leer_etiqueta(T& valor) {
        const Token token = siguiente(entrada);
        return token.tipo == Tipo::dato && convertir(token.texto, valor);
    }

    bool leer_perfecto(const Hueco& hueco, std::size_t altura) {
        T valor;
        if (!leer_etiqueta(valor))
            return false;
        const Nodo nodo = colocar(hueco, valor);
        return altura == 0 || (leer_perfecto({nodo, true}, altura - 1)
                               && leer_perfecto({nodo, false}, altura - 1));
    }

    bool leer_cadena(Hueco hueco, std::size_t cantidad, bool dejar_continuacion) {
        for (std::size_t i = 0; i < cantidad; ++i) {
            T valor;
            if (!leer_etiqueta(valor))
                return false;
            hueco = {colocar(hueco, valor), false};
        }
        if (dejar_continuacion)
            pendientes.push_back(hueco);
        return true;
    }

    bool procesar(const Token& token) {
        if (pendientes.empty() || token.tipo == Tipo::error)
            return false;
        if (token.tipo == Tipo::nulos) {
            if (token.cantidad > pendientes.size())
                return false;
            pendientes.resize(pendientes.size() - token.cantidad);
            return true;
        }

        const Hueco hueco = pendientes.back();
        pendientes.pop_back();
        if (token.tipo == Tipo::perfecto) {
            const auto limite = std::numeric_limits<typename bintree<T>::size_type>::digits;
            return token.cantidad < static_cast<std::size_t>(limite)
                   && leer_perfecto(hueco, token.cantidad);
        }
        if (token.tipo == Tipo::hoja_derecha)
            return leer_cadena(hueco, 2, false);
        if (token.tipo == Tipo::cadena_derecha)
            return leer_cadena(hueco, token.cantidad, true);

        T valor;
        if (!convertir(token.texto, valor))
            return false;

        const Nodo nodo = colocar(hueco, valor);
        // La cima de la pila debe corresponder al siguiente hueco en preorden.
        pendientes.push_back({nodo, false});
        pendientes.push_back({nodo, true});
        return true;
    }

public:
    Lector(std::istream& flujo) : entrada(flujo), reconstruido(), pendientes{{Nodo(), false}} {}

    bool leer(bintree<T>& arbol) {
        for (Token token = siguiente(entrada); token.tipo != Tipo::fin; token = siguiente(entrada)) {
            if (!procesar(token))
                return false;
        }
        arbol = reconstruido;
        return true;
    }
};

} // namespace serializacion_arbol

/// Lee un árbol completo del flujo y asigna el resultado cuando la entrada es válida.
template <class T>
std::istream& operator>>(std::istream& entrada, bintree<T>& arbol) {
    std::istream::sentry inicio(entrada, true);
    if (inicio && !serializacion_arbol::Lector<T>(entrada).leer(arbol))
        entrada.setstate(std::ios::failbit);
    return entrada;
}

/// Escribe el árbol en preorden con los centinelas compactados.
template <class T>
std::ostream& operator<<(std::ostream& salida, const bintree<T>& arbol) {
    serializacion_arbol::Escritor<T>(salida).escribir(arbol.root(), true);
    return salida;
}

/// Escribe el preorden clásico, con un x por cada hijo vacío.
template <class T>
std::ostream& escribir_preorden_clasico(std::ostream& salida, const bintree<T>& arbol) {
    serializacion_arbol::Escritor<T>(salida).escribir(arbol.root(), false);
    return salida;
}

#endif
