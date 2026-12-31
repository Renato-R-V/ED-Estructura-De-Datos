/*
Ejercicio 3. Camino de suma mínima
Fuente: 4.ej-bintree.pdf, página 7.

Devolver las etiquetas del camino desde la raíz hasta una hoja cuya suma
sea mínima. Incluir la raíz y la hoja en la lista. No usar iteradores.
*/

#include <iostream>
#include <list>
#include <stack>
#include <utility>
#include <limits>
#include "fic-bintree/bintree.h"

using namespace std;

pair<int, list<int>> caminodemenores(bintree<int>::node n){

    list<pair<int, list<int>>> subcaminos;
    pair<int, list<int>> mi_camino_izq;
    mi_camino_izq.first += *n;
    mi_camino_izq.second.push_front(*n);
    
    //para la recursividad - recoger val anterior
    bintree<int>::node aux(n);
    while(!aux.parent().null()){
        aux = aux.parent();
        mi_camino_izq.first += *aux;
        mi_camino_izq.second.push_front(*aux);
    }


    while( !n.left().null() || !n.right().null() ){

        if(!n.right().null()){
            pair<int, list<int>> mi_camino_drc = caminodemenores(n.right());
            subcaminos.push_back(mi_camino_drc);
        }

        if(!n.left().null()){
            n = n.left();
            mi_camino_izq.first += *n;
            mi_camino_izq.second.push_back(*n);
        }else{
            break;
        }
    }

    // encontrar el mayor camino
    pair<int, list<int>> menor = mi_camino_izq;
    for(const pair<int, list<int>> &x : subcaminos){
        if(menor.first > x.first) menor = x;
    }
    return menor;
}

int main() {
    bintree<int> arbol(1);
    auto raiz = arbol.root();
    arbol.insert_left(raiz, 14);
    arbol.insert_right(raiz, 5);
    arbol.insert_left(raiz.left(), 77);
    arbol.insert_right(raiz.left(), 6);
    arbol.insert_left(raiz.right(), 109);
    arbol.insert_left(raiz.left().right(), 3);
    arbol.insert_right(raiz.left().right(), 8);

    const pair<int, list<int>> resultado = caminodemenores(raiz);
    const pair<int, list<int>> esperado{24, {1, 14, 6, 3}};

    std::cout << "Suma: " << resultado.first << "\nCamino:";
    for (int etiqueta : resultado.second) {
        std::cout << ' ' << etiqueta;
    }
    std::cout << '\n';
    if (resultado != esperado) {
        std::cerr << "Prueba fallida: se esperaba suma 24 y camino 1 14 6 3.\n";
        return 1;
    }

    std::cout << "Prueba superada.\n";
    return 0;
}
