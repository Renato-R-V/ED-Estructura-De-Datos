# Examen tipo test: listas e iteradores en C++

**36 preguntas · 4 opciones · una sola respuesta correcta por pregunta**  
Tiempo orientativo: 60 minutos. Nombre: ____________________ Fecha: __________

## Instrucciones

- Las preguntas 1–4 reproducen los cuatro ejercicios tipo test finales de `5.2-.ej-listas.pdf`, en su orden y con las mismas opciones. Solo se normalizan la presentación y la puntuación.
- Las preguntas 5–36 son nuevas, basadas en `4.1- STL-introtipos.pdf`, `4.2-STL-lin.pdf` y `5.1-tdalin-propuestos.pdf`.
- Cada pregunta es independiente. Se usa C++17, se suponen incluidas las cabeceras necesarias y `using namespace std;`. Salvo indicación, los booleanos se imprimen como `0` o `1`.
- `{1,2,3}` indica el contenido de una lista en orden de recorrido. Las funciones de los ejercicios propuestos quedan definidas en sus enunciados; no necesitas memorizar su implementación.
- Un iterador inválido no puede usarse para acceder al elemento ni continuar el recorrido. El comportamiento indefinido no garantiza una salida ni una excepción.
- Marca A, B, C o D en la hoja final. Deja el solucionario aparte hasta terminar.

## Bloque A · Ejercicios originales de las diapositivas

### Pregunta 01

Sea L una lista con los elementos (4, 7, 6, 5, 3). Se aplica el siguiente código. ¿Cuál de estas opciones es verdadera?

```cpp
list<int>::iterator p, q;
p = L.begin();
q = ++p;
p = ++q;
p = L.erase(p);
```

- **A.** *p = *q = 7.
- **B.** *p = 5; *q = 7.
- **C.** *p = 5 y q es inválido.
- **D.** p y q son inválidos.

### Pregunta 02

Dada la lista L = (1, 5, 7, 9, 4), ¿cuál de las siguientes opciones es válida después de aplicar estas operaciones? Se suponen p y q declarados como iteradores de la lista.

```cpp
q = L.begin();
p = q++;
p++;
q++;
p = L.erase(p);
```

- **A.** *p = 1 y q es inválido.
- **B.** *p = 7 y *q = 7.
- **C.** *p = 7 y q es inválido.
- **D.** *p = 9 y *q = 5.

### Pregunta 03

Sea L una lista con los elementos (1, 3, 5). Se aplica el siguiente código. ¿Cuál de estas opciones es verdadera?

```cpp
list<int>::iterator p, q, r;
p = L.begin();
q = p++;
r = L.erase(p);
```

- **A.** *p = 3, *r = 5, *q = 1.
- **B.** p es inválido, *r = 5, *q = 3.
- **C.** p es inválido, *r = 5, *q = 1.
- **D.** p es inválido, *r = 5 y q es inválido.

### Pregunta 04

La siguiente función debe intercambiar el elemento en la posición p con el de la posición siguiente q, suponiendo que ambas posiciones contienen elementos. ¿Qué fragmento completa correctamente la función?

```cpp
void swap(list<int>& L, list<int>::iterator p) {
    int x;
    list<int>::iterator q;
    // ...
}
```

- **A.** `q = p; x = *++q; L.erase(q); L.insert(p, x);`
- **B.** `x = *++p; p = L.erase(p); L.insert(p, x);`
- **C.** `x = *++p; L.erase(p); L.insert(p, x);`
- **D.** `x = *p; p = L.erase(p); L.insert(p, x);`

## Bloque B · Preguntas nuevas

### Pregunta 05

¿Qué imprime este fragmento?

```cpp
list<int> a(3);
list<int> b{3};
cout << a.size() << ' ' << a.front() << ' '
     << b.size() << ' ' << b.front();
```

- **A.** 3 0 1 3
- **B.** 3 3 3 3
- **C.** 1 3 1 3
- **D.** No puede saberse: a contiene enteros sin inicializar.

### Pregunta 06

Con p en la posición indicada, ¿cuál de las siguientes expresiones NO es válida para este tipo de iterador?

```cpp
list<int> L{10, 20, 30, 40};
auto p = L.begin();
```

- **A.** ++p
- **B.** *p
- **C.** p + 2
- **D.** p == L.end()

### Pregunta 07

¿Qué imprime este fragmento?

```cpp
list<int> L{10, 20, 30};
auto p = L.begin();
++p;
auto q = L.insert(p, 99);
cout << *p << ' ' << *q;
```

- **A.** 99 20
- **B.** 20 99
- **C.** 99 99
- **D.** Tiene comportamiento indefinido: insert invalida p.

### Pregunta 08

¿Qué afirmación es correcta después de ejecutar este código?

```cpp
list<int> L{4, 7};
auto p = L.end();
--p;
p = L.erase(p);
```

- **A.** p apunta al elemento 4.
- **B.** p sigue apuntando al elemento 7.
- **C.** L está vacía y p == L.begin().
- **D.** L contiene {4} y p == L.end().

### Pregunta 09

Una list<int> tiene n elementos. No disponemos de un iterador interior y queremos insertar un valor antes de la posición n/2, contando desde cero. ¿Cuál es el coste total en el peor caso?

- **A.** O(1), porque toda inserción en una lista es constante.
- **B.** O(log n), porque la lista es doblemente enlazada.
- **C.** O(n), por el recorrido necesario para alcanzar la posición.
- **D.** O(n²), porque deben desplazarse los nodos posteriores.

### Pregunta 10

Sin activar boolalpha, ¿qué imprime el fragmento?

```cpp
list<int> L{1, 8, 5};
auto ultimo = L.end();
--ultimo;
auto p = find(L.begin(), ultimo, 5);
cout << (p == ultimo) << ' ' << (p == L.end());
```

- **A.** 1 0
- **B.** 0 1
- **C.** 0 0
- **D.** 1 1

### Pregunta 11

¿Cuál de estas expresiones puede evaluarse válidamente justo después del código?

```cpp
list<int> L{1, 4, 9};
auto p = find(L.begin(), L.end(), 6);
```

- **A.** *p
- **B.** p == L.end()
- **C.** ++p
- **D.** L.erase(p)

### Pregunta 12

Dada list<int> L{4, 9, 1, 7}, ¿qué sentencia es válida y deja L en el orden {9, 7, 4, 1}?

- **A.** sort(L.begin(), L.end(), greater<int>());
- **B.** L.sort();
- **C.** reverse(L.begin(), L.end());
- **D.** L.sort(greater<int>());

### Pregunta 13

¿Qué afirmación es correcta al terminar?

```cpp
list<int> L{7, 7, 9};
auto p = L.begin();
auto q = p;
++q;
L.erase(p);
```

- **A.** p y q son inválidos porque apuntaban al valor 7.
- **B.** p es inválido; q es válido y *q == 7.
- **C.** p y q son válidos y ambos apuntan al 9.
- **D.** p es válido; q es inválido.

### Pregunta 14

¿Cómo queda L y a qué elemento apuntan q y r?

```cpp
list<int> L{1, 2, 3, 4};
auto p = L.begin(); ++p;       // 2
auto q = L.end(); --q;         // 4
auto r = L.erase(p, q);
```

- **A.** L={1}; q y r son inválidos.
- **B.** L={1,3,4}; *q=4 y *r=3.
- **C.** L={1,4}; *q=4 y *r=4.
- **D.** L={1,4}; q es inválido y *r=4.

### Pregunta 15

Se quiere borrar todos los pares de cualquier list<int> L, incluida una lista vacía. ¿Qué fragmento es correcto?

**A.**

```cpp
for (auto p=L.begin(); p!=L.end(); ++p)
    if (*p%2==0) L.erase(p);
```

**B.**

```cpp
for (auto p=L.begin(); p!=L.end(); ++p)
    if (*p%2==0) p=L.erase(p);
```

**C.**

```cpp
for (auto p=L.begin(); p!=L.end(); )
    if (*p%2==0) L.erase(p);
    else ++p;
```

**D.**

```cpp
for (auto p=L.begin(); p!=L.end(); )
    if (*p%2==0) p=L.erase(p);
    else ++p;
```


### Pregunta 16

¿Cuál es el contenido final de L?

```cpp
list<int> L{2, 2, 1, 2, 2, 1};
L.unique();
```

- **A.** {2,1}
- **B.** {1,2}
- **C.** {2,2,1,2,2,1}
- **D.** {2,1,2,1}

### Pregunta 17

Dada list<int> L{3,1,3,2,1}, se desea una sola aparición de cada valor y orden ascendente. ¿Qué secuencia lo consigue?

- **A.** L.sort(); L.unique();
- **B.** L.unique(); L.sort();
- **C.** L.reverse(); L.unique();
- **D.** L.unique(); L.reverse();

### Pregunta 18

¿Cuál es el contenido final de L?

```cpp
list<int> L{1, 3, 1, 2, 1};
L.remove(1);
```

- **A.** {3,1,2,1}
- **B.** {1,1,2,1}
- **C.** {3,2}
- **D.** {1,3,2,1}

### Pregunta 19

¿Qué contienen las dos listas al terminar?

```cpp
list<int> a{1, 4};
list<int> b{2, 3};
auto p = a.begin(); ++p;
a.splice(p, b);
```

- **A.** a={1,4,2,3}; b={}
- **B.** a={1,2,3,4}; b={2,3}
- **C.** a={1,2,3,4}; b={}
- **D.** a={2,3,1,4}; b={}

### Pregunta 20

¿Cuál es el resultado de esta transferencia?

```cpp
list<int> a{9};
list<int> b{1, 2, 3, 4};
auto primero = b.begin(); ++primero;  // 2
auto ultimo = primero;
++ultimo; ++ultimo;                   // 4
a.splice(a.end(), b, primero, ultimo);
```

- **A.** a={9,2,3}; b={1,4}
- **B.** a={9,2,3,4}; b={1}
- **C.** a={2,3,9}; b={1,4}
- **D.** a={9,1,2,3,4}; b={}

### Pregunta 21

Ambas listas están ordenadas. ¿Cuál es el resultado?

```cpp
list<int> a{1, 3, 3};
list<int> b{2, 3, 4};
a.merge(b);
```

- **A.** a={1,2,3,4}; b={}
- **B.** a={1,2,3,3,3,4}; b={2,3,4}
- **C.** a={1,3,3,2,3,4}; b={}
- **D.** a={1,2,3,3,3,4}; b={}

### Pregunta 22

¿Cómo queda L?

```cpp
list<int> L{3, 1, 2};
L.reverse();
```

- **A.** {1,2,3}
- **B.** {2,1,3}
- **C.** {3,2,1}
- **D.** {3,1,2}

### Pregunta 23

Para list<int> L{5,6,7}, ¿cuál de estas expresiones accede válidamente al valor 7?

- **A.** *L.end()
- **B.** L[2]
- **C.** L.back()
- **D.** *(L.begin()+2)

### Pregunta 24

Sea list<int> L; una lista inicialmente vacía. ¿Qué operación es válida?

- **A.** L.insert(L.end(), 5);
- **B.** L.erase(L.end());
- **C.** cout << L.front();
- **D.** L.pop_back();

### Pregunta 25

En addElements, L está ordenada y vale {1,1,4}. Se insertan ordenadamente los valores 4,4,7. La función devuelve cuántos valores distintos aparecen repetidos en la lista final; cada valor cuenta una sola vez aunque tenga tres o más copias. ¿Qué devuelve?

- **A.** 1
- **B.** 2
- **C.** 3
- **D.** 4

### Pregunta 26

En suaviza_lista, la desviación de una ventana se define como la mayor diferencia absoluta entre dos de sus valores. Para la ventana de elementos consecutivos {1,3,5}, ¿cuál es esa desviación?

- **A.** 2, por la mayor diferencia entre vecinos.
- **B.** 3, por el número de elementos.
- **C.** 4, por la diferencia entre máximo y mínimo.
- **D.** 5, por el máximo valor.

### Pregunta 27

compacta recibe L={1,2,3,4} y tamaños de grupo que se extraen en el orden 2,0,-1,2. Cada tamaño positivo sustituye los siguientes elementos originales aún no procesados por su suma; los tamaños no positivos se ignoran. ¿Cómo queda L?

- **A.** {3,7}
- **B.** {10}
- **C.** {3,0,-1,7}
- **D.** {1,2,3,4}

### Pregunta 28

join_list concatena listas completas y consecutivas hasta alcanzar longitud al menos M, emite ese grupo y continúa. En esta pregunta se conserva el último grupo aunque quede corto. Para VL1={{1,2},{3},{4,5,6},{7}} y M=3, ¿cuál es VL2?

- **A.** {{1,2,3},{4,5,6,7}}
- **B.** {{1,2,3},{4,5,6}}
- **C.** {{1,2,3,4,5,6,7}}
- **D.** {{1,2,3},{4,5,6},{7}}

### Pregunta 29

deja1solo conserva el primer elemento de cada tramo máximo de pares consecutivos o de impares consecutivos. Para L={2,4,1,3,2,8,7,5}, ¿cuál es el resultado?

- **A.** {2,4,1,3,8,7,5}
- **B.** {2,1,2,7}
- **C.** {2,1}
- **D.** {4,3,8,5}

### Pregunta 30

ascendente divide la lista en tramos consecutivos máximos estrictamente crecientes: una igualdad también rompe el tramo. Para L={1,2,2,3,0}, ¿qué lista de listas se obtiene?

- **A.** {{1,2,2,3},{0}}
- **B.** {{0,1,2,2,3}}
- **C.** {{1,2},{2,3},{0}}
- **D.** {{1},{2},{2},{3},{0}}

### Pregunta 31

contenido(LL,L) devuelve true si cada valor de L pertenece a exactamente una sublista de LL. Si LL={{4,4},{1,2},{5}} y L={4,5}, ¿qué resultado y justificación son correctos?

- **A.** false, porque 4 aparece dos veces.
- **B.** false, porque L no está completa en una única sublista.
- **C.** true: basta aparecer en alguna sublista, incluso si también aparece en otras.
- **D.** true: 4 pertenece a una sola sublista y 5 a una sola sublista.

### Pregunta 32

sign_join extrae y concatena primero el prefijo no negativo actual de cada lista en orden VL[0], VL[1], etc.; después hace lo mismo con los prefijos negativos. Repite estas rondas hasta agotarlas. Para VL={{0,2,-1,3},{4,-2,-3,5}}, ¿qué lista genera?

- **A.** {0,2,3,4,5,-1,-2,-3}
- **B.** {0,2,4,-1,-2,-3,3,5}
- **C.** {0,2,-1,3,4,-2,-3,5}
- **D.** {2,4,0,-1,-2,-3,3,5}

### Pregunta 33

¿Cuál es el contenido final de L?

```cpp
list<int> L{1, 2, 3};
for (auto x : L) x *= 2;
for (auto& x : L) ++x;
```

- **A.** {3,5,7}
- **B.** {1,2,3}
- **C.** {2,4,6}
- **D.** {2,3,4}

### Pregunta 34

¿Qué imprime el fragmento?

```cpp
list<int> L{4, 7, 9};
auto p = L.rbegin();
++p;
cout << *p;
```

- **A.** 7
- **B.** 9
- **C.** 4
- **D.** No compila: list no admite recorrido inverso.

### Pregunta 35

¿Qué imprime este código, sin activar boolalpha?

```cpp
list<int> L{7, 7};
auto p = L.begin();
auto q = p; ++q;
cout << (*p == *q) << ' ' << (p == q);
```

- **A.** 0 1
- **B.** 1 1
- **C.** 1 0
- **D.** 0 0

### Pregunta 36

¿Cuál es el contenido final de L?

```cpp
list<int> L{-2, 0, 3, -1, 4};
L.remove_if([](int x) { return x < 0; });
```

- **A.** {-2,-1}
- **B.** {0,3,4}
- **C.** {0,3,-1,4}
- **D.** {-2,0,3,-1,4}

## Hoja de respuestas

| Pregunta | Respuesta | Pregunta | Respuesta | Pregunta | Respuesta |
| --- | --- | --- | --- | --- | --- |
| 01 | ____ | 13 | ____ | 25 | ____ |
| 02 | ____ | 14 | ____ | 26 | ____ |
| 03 | ____ | 15 | ____ | 27 | ____ |
| 04 | ____ | 16 | ____ | 28 | ____ |
| 05 | ____ | 17 | ____ | 29 | ____ |
| 06 | ____ | 18 | ____ | 30 | ____ |
| 07 | ____ | 19 | ____ | 31 | ____ |
| 08 | ____ | 20 | ____ | 32 | ____ |
| 09 | ____ | 21 | ____ | 33 | ____ |
| 10 | ____ | 22 | ____ | 34 | ____ |
| 11 | ____ | 23 | ____ | 35 | ____ |
| 12 | ____ | 24 | ____ | 36 | ____ |

Aciertos: ____ / 36. Nota de práctica sin penalización: aciertos × 10 / 36.
