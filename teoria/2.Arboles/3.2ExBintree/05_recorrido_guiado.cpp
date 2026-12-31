/*
Ejercicio 5. Recorrido guiado
Fuente: 4.ej-bintree.pdf, página 13.

Listar primero la raíz de un árbol binario de enteros. Después, listar
el nodo con menor etiqueta entre los nodos disponibles aún sin listar,
independientemente de su rama. Un nodo está disponible cuando ya se ha
listado su padre. Se permiten estructuras auxiliares.

En el ejemplo del PDF el recorrido es 21, 5, 4, 2, 8, 7, 9, 10.
*/

#include <iostream>
#include <regex>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include "fic-bintree/bintree.h"

using namespace std;
using node = bintree<int>::node;

void recorrido_guiado(bintree<int>& a){

    struct NodoMayor{
        bool operator()(const node& ant, const node& sig) const {
                return *ant > *sig;
        }
    };
    priority_queue<node , vector<node> ,NodoMayor> disponibles;

    node mi_nodo = a.root();
    disponibles.push(mi_nodo);
    cout << *mi_nodo;

    while( !disponibles.empty()){

        if(!mi_nodo.right().null()){
            disponibles.push(mi_nodo.right());
        }

        if(!mi_nodo.left().null()){
            disponibles.push(mi_nodo.left());
        }

        mi_nodo = disponibles.top();
        cout << ' ' << *mi_nodo;
        disponibles.pop();
    }
    cout << '\n';
};

int main() {
    bintree<int> arbol(21);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 8);
    arbol.insert_right(raiz, 5);
    arbol.insert_left(raiz.left(), 10);
    arbol.insert_right(raiz.left(), 7);
    arbol.insert_left(raiz.right(), 4);
    arbol.insert_right(raiz.right(), 9);
    arbol.insert_right(raiz.right().left(), 2);

    // Salida esperada al ejecutar: 21 5 4 2 8 7 9 10
    std::ostringstream salida;
    auto* buffer_original = std::cout.rdbuf(salida.rdbuf());
    recorrido_guiado(arbol);
    std::cout.rdbuf(buffer_original);

    const std::string mensaje = salida.str();
    std::cout << mensaje;

    const std::regex entero("-?[0-9]+");
    std::vector<int> etiquetas;
    for (std::sregex_iterator it(mensaje.begin(), mensaje.end(), entero), fin;
         it != fin; ++it) {
        etiquetas.push_back(std::stoi(it->str()));
    }
    return etiquetas == std::vector<int>{21, 5, 4, 2, 8, 7, 9, 10} ? 0 : 1;
}
