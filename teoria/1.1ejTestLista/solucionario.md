# Solucionario: listas e iteradores en C++

Respuestas del examen de 36 preguntas. Las páginas citadas se cuentan desde la primera página de cada PDF, empezando en 1.

## Plantilla de corrección

| Pregunta | Clave | Pregunta | Clave | Pregunta | Clave |
| --- | --- | --- | --- | --- | --- |
| 01 | C | 13 | B | 25 | B |
| 02 | B | 14 | C | 26 | C |
| 03 | C | 15 | D | 27 | A |
| 04 | A | 16 | D | 28 | D |
| 05 | A | 17 | A | 29 | B |
| 06 | C | 18 | C | 30 | C |
| 07 | B | 19 | C | 31 | D |
| 08 | D | 20 | A | 32 | B |
| 09 | C | 21 | D | 33 | D |
| 10 | A | 22 | B | 34 | A |
| 11 | B | 23 | C | 35 | C |
| 12 | D | 24 | A | 36 | B |

## Respuestas razonadas

### 01 · Respuesta C

Tras q = ++p, ambos apuntan al 7. Tras p = ++q, ambos apuntan al 6. erase elimina el 6 y devuelve el iterador al 5, que se asigna a p. q sigue asociado al nodo eliminado y queda inválido. No puede leerse *q.

**Base:** 5.2-.ej-listas.pdf, p. 39; resolución en pp. 40–41.

### 02 · Respuesta B

p = q++ deja p en 1 y q en 5. Después p++ lleva p al 5 y q++ lleva q al 7. Al borrar el 5, erase devuelve el iterador al 7 y se asigna a p. q no apuntaba al nodo borrado y conserva su validez.

**Base:** 5.2-.ej-listas.pdf, p. 42; opciones y resolución en pp. 43–44.

### 03 · Respuesta C

El postincremento copia primero la posición del 1 a q y después mueve p al 3. erase elimina el 3 y devuelve la posición del 5, que recibe r. Como no se reasigna p, p queda inválido. q continúa en el 1.

**Base:** 5.2-.ej-listas.pdf, p. 45; resolución en pp. 46–47.

### 04 · Respuesta A

A guarda el valor del sucesor, borra ese sucesor y lo inserta antes de p: (A,B) pasa a (B,A). B borra B y lo reinserta en la misma posición; D hace lo mismo con A. C utiliza p después de invalidarlo. Se intercambia el orden de los valores: A destruye el nodo del sucesor y crea otro, por lo que no conserva la identidad de todos los nodos.

**Base:** 5.2-.ej-listas.pdf, pp. 48–49; opciones y resolución en pp. 50–51.

### 05 · Respuesta A

a(3) crea tres enteros con valor cero; b{3} crea un único elemento cuyo valor es 3. Los paréntesis eligen el constructor por tamaño y las llaves el de lista de inicialización. Precisión respecto de la p. 26: en C++17, list<int>(n) no deja los enteros con valor indeterminado.

**Base:** 4.1- STL-introtipos.pdf, p. 26 (constructores); ampliación a inicialización con llaves.

### 06 · Respuesta C

El iterador de list es bidireccional: admite ++ y -- dentro de sus límites, pero no aritmética de acceso aleatorio como p + 2. La lista tampoco ofrece operator[].

**Base:** 4.1- STL-introtipos.pdf, pp. 25–27; 4.2-STL-lin.pdf, p. 38.

### 07 · Respuesta B

insert(p,99) inserta antes del 20 y devuelve el iterador al 99. El iterador p conserva el nodo del 20. Insertar no invalida los iteradores existentes de una list; para hacer que p señale al nuevo elemento habría que asignarle el resultado.

**Base:** 4.1- STL-introtipos.pdf, p. 28; 4.2-STL-lin.pdf, pp. 41–42 y 46.

### 08 · Respuesta D

--end() lleva al último elemento porque la lista no está vacía. Al borrarlo, erase devuelve end(). Queda el 4. El p resultante se puede comparar, pero no desreferenciar.

**Base:** 4.1- STL-introtipos.pdf, p. 29 y pp. 90–91; 4.2-STL-lin.pdf, p. 43.

### 09 · Respuesta C

Una vez disponible el iterador, insertar un elemento cuesta O(1). Alcanzar desde begin() la posición intermedia exige O(n) pasos. No hay desplazamiento de los elementos posteriores ni búsqueda binaria por enlaces.

**Base:** 4.1- STL-introtipos.pdf, pp. 25–27 y 31; 4.2-STL-lin.pdf, pp. 38 y 46.

### 10 · Respuesta A

El rango [begin(),ultimo) excluye el 5 final. Como no hay coincidencias dentro del rango, find devuelve su extremo ultimo, no necesariamente L.end(). ultimo sigue apuntando a un elemento válido, pero ese elemento quedó fuera de la búsqueda.

**Base:** 4.1- STL-introtipos.pdf, pp. 89–91 y 98 (rangos y find).

### 11 · Respuesta B

find no encuentra 6 y devuelve L.end(). Comparar ese iterador es válido. Desreferenciarlo, incrementarlo o pasarlo a erase de un solo elemento incumple las condiciones de esas operaciones.

**Base:** 4.1- STL-introtipos.pdf, pp. 88–91 y 98; 4.2-STL-lin.pdf, p. 43.

### 12 · Respuesta D

El método list::sort admite greater<int>() para ordenar de mayor a menor. La función genérica std::sort exige iteradores de acceso aleatorio; los de list son bidireccionales. L.sort() ordena de menor a mayor y reverse solo invierte el orden existente, dando {7,1,9,4}. Otros algoritmos genéricos, como find o reverse, sí son compatibles con list.

**Base:** 4.1- STL-introtipos.pdf, p. 102; 4.2-STL-lin.pdf, pp. 38 y 49.

### 13 · Respuesta B

La invalidez depende del nodo eliminado, no de que sus valores sean iguales. p apuntaba al primer 7 y queda inválido. q apuntaba al segundo 7, cuyo nodo permanece. erase no reasigna automáticamente p si se ignora su resultado.

**Base:** 4.2-STL-lin.pdf, p. 43; aplicación de la regla de 5.2-.ej-listas.pdf, pp. 39–47.

### 14 · Respuesta C

erase(p,q) elimina el rango [p,q): borra 2 y 3, pero excluye el nodo 4. q sigue siendo válido y erase devuelve precisamente el iterador al elemento que sigue al rango borrado, el 4. p queda inválido.

**Base:** 4.2-STL-lin.pdf, pp. 43 y 47 (erase de rangos).

### 15 · Respuesta D

D reasigna el iterador devuelto por erase y solo incrementa cuando no borra. A y C reutilizan un iterador invalidado. B incrementa otra vez después del borrado: puede saltar un par consecutivo y, si borra el último, intenta incrementar end().

**Base:** 4.2-STL-lin.pdf, pp. 43 y 53–54 (borrado seguro durante el recorrido).

### 16 · Respuesta D

unique elimina repeticiones consecutivas, conservando el primer elemento de cada grupo. No reúne valores iguales que están separados ni ordena la lista.

**Base:** 4.2-STL-lin.pdf, p. 49 y ejemplo de p. 58.

### 17 · Respuesta A

sort reúne las repeticiones y unique las elimina después. En la lista inicial no hay duplicados adyacentes, por lo que hacer unique antes de ordenar no quita ninguno. El resultado correcto es {1,2,3}.

**Base:** 4.2-STL-lin.pdf, pp. 49 y 55–57.

### 18 · Respuesta C

El método remove recibe un valor y elimina todas sus apariciones. No recibe un índice ni elimina únicamente el primer elemento coincidente. Los nodos con 3 y 2 permanecen en su orden.

**Base:** 4.2-STL-lin.pdf, p. 47.

### 19 · Respuesta C

splice transfiere los nodos de b antes de p, conservando su orden. No copia los valores: b queda vacía. El nodo al que apuntaba p sigue siendo el 4.

**Base:** 4.2-STL-lin.pdf, p. 48 y ejemplo de pp. 55–57.

### 20 · Respuesta A

El rango [primero,ultimo) incluye 2 y 3 y excluye 4. La posición a.end() indica insertar al final: es un destino válido de inserción aunque no pueda desreferenciarse.

**Base:** 4.2-STL-lin.pdf, p. 48.

### 21 · Respuesta D

merge intercala en orden los elementos de dos listas que ya están ordenadas y transfiere los nodos del origen, que queda vacío. Conserva todas las repeticiones; no realiza unique. No debe usarse esperando que ordene automáticamente listas desordenadas.

**Base:** 4.2-STL-lin.pdf, pp. 49 y 57.

### 22 · Respuesta B

reverse invierte el orden actual. No es una ordenación descendente: el último elemento pasa a ser el primero, seguido del anterior y así sucesivamente.

**Base:** 4.2-STL-lin.pdf, p. 49.

### 23 · Respuesta C

back devuelve el último elemento de una lista no vacía. end está después del último y no se desreferencia. list no ofrece acceso por índices ni suma de enteros a sus iteradores.

**Base:** 4.2-STL-lin.pdf, pp. 37–38 y 45.

### 24 · Respuesta A

En una lista vacía begin()==end(), y end es una posición válida para insertar. erase de un elemento exige un iterador desreferenciable; front y pop_back exigen que la lista no esté vacía. En C++17, las otras tres operaciones tienen comportamiento indefinido; no hay garantía de excepción ni de diagnóstico.

**Base:** 4.2-STL-lin.pdf, pp. 38 y 41–45.

### 25 · Respuesta B

La lista final es {1,1,4,4,4,7}. Hay dos valores distintos repetidos: 1 y 4. También cuenta la repetición del 1 que ya existía. No se cuentan las copias sobrantes ni el número de inserciones.

**Base:** 5.1-tdalin-propuestos.pdf, p. 2 (addElements).

### 26 · Respuesta C

La pareja más separada es 1 y 5: la desviación es 5−1=4. Solo mirar las diferencias entre vecinos daría erróneamente 2. Se pregunta por la desviación y no por la igualdad con un umbral, que no queda descrita de forma coherente entre el texto y el dibujo de la diapositiva.

**Base:** 5.1-tdalin-propuestos.pdf, p. 3 (suaviza_lista).

### 27 · Respuesta A

El primer 2 agrupa 1+2. Se ignoran 0 y −1. El segundo 2 agrupa 3+4. Las sumas ya generadas no vuelven a consumirse como parte del siguiente grupo.

**Base:** 5.1-tdalin-propuestos.pdf, p. 4 (compacta). Se dan los tamaños en orden de extracción para centrar la pregunta en la lista.

### 28 · Respuesta D

Se emite {1,2,3} al alcanzar tres elementos y después {4,5,6}, que ya tiene tres. El resto {7} se conserva según la convención explícita del enunciado. No se agrega a un grupo ya emitido ni se descarta. Esta convención sigue el ejemplo de la diapositiva, cuyo último grupo también es corto.

**Base:** 5.1-tdalin-propuestos.pdf, p. 5 (join_list).

### 29 · Respuesta B

Los tramos de paridad son {2,4}, {1,3}, {2,8} y {7,5}. Se conserva el primero de cada uno. El segundo 2 no se elimina por haber aparecido antes: pertenece a otro tramo.

**Base:** 5.1-tdalin-propuestos.pdf, p. 6 (deja1solo).

### 30 · Respuesta C

El primer tramo termina antes del segundo 2, porque 2 no es menor que 2. El segundo tramo es {2,3}; el 0 inicia el tercero. Se preserva el orden original: no se ordena la lista. El crecimiento estricto se fija expresamente, como en la separación de los dos 5 del ejemplo.

**Base:** 5.1-tdalin-propuestos.pdf, p. 7 (ascendente).

### 31 · Respuesta D

Se cuentan sublistas que contienen cada valor, no apariciones individuales. Las dos copias de 4 están en una misma sublista. Si 4 perteneciera además a otra sublista, el resultado sería false. Los distintos valores de L no tienen que estar todos en la misma sublista.

**Base:** 5.1-tdalin-propuestos.pdf, p. 8 (contenido).

### 32 · Respuesta B

En la primera ronda salen los prefijos {0,2} y {4}, y después {−1} y {−2,−3}. En la siguiente salen {3} y {5}. El cero es no negativo. Se procesan prefijos consecutivos, no se filtran globalmente todos los positivos antes de todos los negativos.

**Base:** 5.1-tdalin-propuestos.pdf, p. 9 (sign_join).

### 33 · Respuesta D

En el primer bucle x es una copia de cada elemento; multiplicarla no modifica la lista. En el segundo, x es una referencia y ++x sí incrementa el elemento original. La lista acaba con {2,3,4}.

**Base:** 4.1- STL-introtipos.pdf, pp. 18–19 (recorrido por valor y por referencia), aplicado a list.

### 34 · Respuesta A

rbegin() apunta al último elemento, el 9. Incrementar un iterador inverso avanza hacia el principio de la secuencia, de modo que llega al 7. rend(), por su parte, es el límite del recorrido inverso y no se desreferencia.

**Base:** 4.1- STL-introtipos.pdf, p. 30 (iteradores inversos).

### 35 · Respuesta C

Los valores de ambos nodos son iguales, así que *p==*q es true. Los iteradores señalan a nodos distintos, así que p==q es false. La igualdad de elementos no implica igualdad de posiciones.

**Base:** 4.1- STL-introtipos.pdf, pp. 25–28; 5.2-.ej-listas.pdf, pp. 39–47 (posiciones de iteradores).

### 36 · Respuesta B

remove_if elimina todos los elementos para los que el predicado devuelve true: aquí, los dos negativos. Mantiene el orden relativo del resto, incluido el cero. El predicado expresa la condición para borrar, no para conservar.

**Base:** 4.2-STL-lin.pdf, p. 47 (remove_if); ampliación de la notación del predicado con una lambda.

## Precisiones para estudiar con las diapositivas

- `erase(p)` no mueve por sí solo la variable `p`: devuelve el siguiente iterador. `p = L.erase(p)` lo reasigna; `r = L.erase(p)` deja `p` inválido y entrega el siguiente a `r`.
- `end()` es un límite válido para comparar, insertar o cerrar un rango; no es un elemento. `erase(first,last)` y los algoritmos trabajan con rangos semiabiertos `[first,last)`.
- En C++17, `list<int>(n)` crea enteros con valor cero; se precisa así la redacción de `4.1`, p. 26.
- En el ejercicio original 4 se intercambia el orden de los valores mediante borrado e inserción. No se intercambian conservando la identidad de ambos nodos, pese a la descripción visual de `5.2`, p. 48.
- `std::sort` necesita acceso aleatorio; esa exigencia no se extiende a todos los algoritmos genéricos. `find` y `reverse`, por ejemplo, sí funcionan con `list`.
- En las preguntas de `5.1` se explicitan el crecimiento estricto, la conservación del último grupo corto y el tratamiento de prefijos por signo. Así se evitan las ambigüedades de sus dibujos y enunciados. La desviación de la ventana se pregunta sin depender de la igualdad con `maxdif`.

## Fuentes

- [5.2-.ej-listas.pdf](../5.2-.ej-listas.pdf): diapositiva «Listas e Iteradores», p. 37; ejercicios originales, pp. 39, 42–45 y 48–49.
- [4.1- STL-introtipos.pdf](../4.1-%20STL-introtipos.pdf): listas, constructores y operaciones; recorridos, rangos y algoritmos.
- [4.2-STL-lin.pdf](../4.2-STL-lin.pdf): bloque de listas, pp. 34–58.
- [5.1-tdalin-propuestos.pdf](../5.1-tdalin-propuestos.pdf): ejercicios propuestos, pp. 2–9.
