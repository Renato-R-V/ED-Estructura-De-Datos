/*
Ejercicio 7. Etiquetas entre dos niveles
Fuente: 4.ej-bintree.pdf, página 18.

Devolver un vector con las etiquetas de los nodos de A que estén
entre los niveles n1 y n2, ambos incluidos, con 0 <= n1 < n2.
La raíz está en el nivel 0.
*/

#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
#include "fic-bintree/bintree.h"

using node = bintree<int>::node;
std::vector<int> labelinterlevel(bintree<int>& A, int n1, int n2){
    if (A.empty()) return {};
    std::queue<node> pila_actual,pila_hijos, result;

    int i=0;
    pila_actual.push(A.root());

    while(!pila_actual.empty()){
        node entrada = pila_actual.front();
        pila_actual.pop();
        if( !entrada.left().null()) pila_hijos.push(entrada.left());
        if( !entrada.right().null()) pila_hijos.push(entrada.right());

        if(i>=n1 && i<=n2){
            result.push(entrada);
        }
        if(pila_actual.empty()){
            pila_actual.swap(pila_hijos);
            ++i;
        }
    }
    std::vector<int> resultado;
    
    while (!result.empty()) {
        resultado.push_back(*result.front());
        result.pop();
    }

    return resultado;
};

int main() {
    bintree<int> arbol(10);
    arbol.insert_left(arbol.root(), 21);
    arbol.insert_right(arbol.root(), 6);
    arbol.insert_left(arbol.root().left(), 8);
    arbol.insert_right(arbol.root().left(), 11);
    arbol.insert_right(arbol.root().right(), 12);
    arbol.insert_left(arbol.root().left().right(), 6);

    std::vector<int> etiquetas = labelinterlevel(arbol, 1, 2);

    // Salida esperada del PDF: Etiquetas entre niveles 1 y 2: 21 6 8 11 12
    // El enunciado admite cualquier orden para las mismas etiquetas.
    std::cout << "Etiquetas entre niveles 1 y 2:";
    for (int etiqueta : etiquetas) {
        std::cout << ' ' << etiqueta;
    }
    std::cout << '\n';

    std::sort(etiquetas.begin(), etiquetas.end());
    const std::vector<int> esperadas{6, 8, 11, 12, 21};
    return etiquetas == esperadas ? 0 : 1;
}
