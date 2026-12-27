/*
Ejercicio 2. Imprimir por profundidad
Fuente: 4.ej-bintree.pdf, página 5.

Imprimir las etiquetas de los nodos por profundidad de mayor a menor.
Los nodos que tengan la misma profundidad pueden salir en cualquier orden.
*/

#include <algorithm>
#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <stack>
#include "fic-bintree/bintree.h"

void ImprimeProfundidad(bintree<int>& ab){
    // pila_rastear_nodos_por_nv
    std::stack<bintree<int>::node> pila;
    // cola_salida_valores
    std::queue<int> cola;

    pila.push(ab.root());

    while(!pila.empty()){

        bintree<int>::node nodo_entrada = pila.top();
        cola.push(*(nodo_entrada));

        pila.pop();

        if(!nodo_entrada.left().null()){
            pila.push(nodo_entrada.left());
        }
        if(!nodo_entrada.right().null()){
            pila.push(nodo_entrada.right());
        }
    }

    while (!cola.empty()){
        std::cout << cola.front() << ' ';
        cola.pop();
    }
};

int main() {
    bintree<int> arbol(5);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 3);
    arbol.insert_right(raiz, 8);
    arbol.insert_left(raiz.left(), 1);
    arbol.insert_right(raiz.left(), 4);
    arbol.insert_left(raiz.right(), 6);
    arbol.insert_right(raiz.right(), 9);
    arbol.insert_right(raiz.right().left(), 7);

    // Una salida esperada al ejecutar: 7 1 4 6 9 3 8 5
    // El orden dentro de cada nivel puede variar.
    std::ostringstream salida;
    auto* buffer_original = std::cout.rdbuf(salida.rdbuf());
    ImprimeProfundidad(arbol);
    std::cout.rdbuf(buffer_original);

    const std::string mensaje = salida.str();
    std::cout << mensaje;

    const std::regex entero("-?[0-9]+");
    std::vector<int> etiquetas;
    for (std::sregex_iterator it(mensaje.begin(), mensaje.end(), entero), fin;
         it != fin; ++it) {
        etiquetas.push_back(std::stoi(it->str()));
    }

    const std::vector<int> esperado{7, 1, 4, 6, 9, 3, 8, 5};
    if (etiquetas.size() != esperado.size()) {
        return 1;
    }
    // Normalizar solo los grupos de nodos de la misma profundidad.
    std::sort(etiquetas.begin() + 1, etiquetas.begin() + 5);
    std::sort(etiquetas.begin() + 5, etiquetas.begin() + 7);
    return etiquetas == esperado ? 0 : 1;
}
