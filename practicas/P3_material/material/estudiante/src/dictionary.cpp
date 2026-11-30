/**
 * @file dictionary.cpp
 * @brief Implementación del diccionario de palabras sobre un conjunto.
 * @author Renato Ramirez Vida
 */

#include "dictionary.h"

#include <algorithm>
#include <istream>
#include <ostream>

Dictionary::Dictionary() : words() {}

Dictionary::Dictionary(const Dictionary& other) : words(other.words) {}

Dictionary::~Dictionary() {}

void Dictionary::clear() {
    words.clear();
}

unsigned int Dictionary::size() const {
    return static_cast<unsigned int>(words.size());
}

std::vector<std::string> Dictionary::wordsOfLength(int length) {
    std::vector<std::string> resultado;
    if (length < 0)
        return resultado;

    const auto longitud = static_cast<std::string::size_type>(length);
    for (const std::string& palabra : words) {
        if (palabra.size() == longitud)
            resultado.push_back(palabra);
    }
    return resultado;
}

int Dictionary::getOccurrences(const char c) {
    std::string::size_type apariciones = 0;
    for (const std::string& palabra : words)
        apariciones += std::count(palabra.begin(), palabra.end(), c);

    return static_cast<int>(apariciones);
}

void Dictionary::anade(const Dictionary& dic) {
    if (this != &dic)
        words.insert(dic.words.begin(), dic.words.end());
}

bool Dictionary::insert(const std::string& val) {
    return words.insert(val).second;
}

Dictionary& Dictionary::operator=(const Dictionary& dic) {
    words = dic.words;
    return *this;
}

std::istream& operator>>(std::istream& is, Dictionary& dic) {
    std::istream::sentry entrada(is, true);
    if (!entrada)
        return is;

    Dictionary leido;
    std::string palabra;
    while (is.good() && !std::ws(is).eof() && (is >> palabra))
        leido.insert(palabra);

    if (is)
        dic.words.swap(leido.words);

    return is;
}

std::ostream& operator<<(std::ostream& os, const Dictionary& dic) {
    for (const std::string& palabra : dic.words)
        os << palabra << '\n';

    return os;
}
