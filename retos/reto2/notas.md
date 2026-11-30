

## Trabajo de la IA
### representar mis apuntes en markdown
### implementacion de las funciones:



---
---
---

# Patrones de reducción de centinelas en árboles binarios

## Familia 1: Patrones de `x` consecutivas

### 1. Patrón `y` (hoja = `x x`)
Agrupa los dos punteros nulos de cualquier nodo hoja.

```text
Solo x:                 Con patrón y:

   A                       A
  / \                      |
 x   x                     y
```

* **Sin patrón:** `A x x` (2 centinelas)
* **Con patrón:** `A y` (1 centinela)

---

### 2. Patrón `z` (hoja izquierda + padre sin hijo derecho = `x x x`)
En preorden, los dos `x` de la hoja `B` salen justo antes del `x` derecho de `A`, formando tres `x` seguidos.

```text
Solo x:                 Con patrón z:

     A                       A
    / \                     / \
   B   x                   B   \
  / \                      |    +--> z
 x   x                     +---/
```

* **Sin patrón:** `A B x x x` (3 centinelas)
* **Con patrón:** `A B z` (1 centinela)

---

### 3. Patrón `X(k)` (racha de $k$ nulos seguidos)
Generaliza `y` y `z` para cualquier rama larga sesgada a la izquierda. Ejemplo con $k = 4$:

```text
Solo x:                 Con patrón X(4):

       A                       A
      / \                     / \
     B   x                   B   \
    / \                     / \   \
   C   x                   C   \   +--> X(4)
  / \                      |    \ /
 x   x                     +-----+
```

* **Sin patrón:** `A B C x x x x` (4 centinelas)
* **Con patrón:** `A B C X(4)` (1 símbolo + número `4`)

---

### 4. Patrón `EOF` (borrado de la racha final)
Los centinelas intermedios (`B`) se conservan para saber cuándo saltar a `C`, pero todos los `x` tras el último nodo real (`D`) se eliminan porque el fin de archivo indica que ya no hay más nodos.

```text
Solo x:                 Con EOF (truncado final):

      A                       A
     / \                     / \
    B   C                   B   C
   / \ / \                 / \ /
  x  x D  x               x  x D   [fin de archivo]
      / \
     x   x
```

* **Sin patrón:** `A B x x C D x x x` (5 centinelas)
* **Con patrón:** `A B x x C D` (2 centinelas; 3 eliminados a coste 0)

---

## Familia 2: Macropatrones estructurales

El símbolo se coloca **delante** del bloque en el fichero: el lector identifica el código, lee los nodos puros correspondientes y reconstruye las ramas nulas sin haber escrito ninguna `x`.

### 5. Patrón `c` (trío hoja o *cereza*)
Padre con dos hijos que son ambos hojas. Elimina 4 `x` de golpe.

```text
Solo x:                 Con patrón c:

      P                     +-------+
     / \                  c |   P   |
    I   D                   |  / \  |
   / \ / \                  | I   D |
  x  x x  x                 +-------+
```

* **Sin patrón:** `P I x x D x x` (4 centinelas)
* **Con patrón:** `c P I D` (1 centinela)

---

### 6. Patrón `P(h)` (subárbol perfecto de altura $h$)
Generaliza el trío hoja a cualquier subárbol completamente lleno de altura $h$. Ejemplo con `P(2)` (7 nodos y 8 `x` en la base):

```text
Solo x:
              1
           /     \
          2       3
         / \     / \
        4   5   6   7
       / \ / \ / \ / \
       x x x x x x x x

Con patrón P(2):
        +-------------+
   P(2) |      1      |
        |    /   \    |
        |   2     3   |
        |  / \   / \  |
        | 4   5 6   7 |
        +-------------+
```

* **Sin patrón:** `1 2 4 x x 5 x x 3 6 x x 7 x x` (8 centinelas)
* **Con patrón:** `P(2) 1 2 4 5 3 6 7` (1 símbolo + altura `2`)

---

### 7. Patrón `d` (padre con solo hijo derecho hoja)
Compacta un caso donde los 3 `x` están separados por el nodo `B` (`x`, luego `B`, luego `x x`).

```text
Solo x:                 Con patrón d:

   A                       +-----+
  / \                    d |  A  |
 x   B                     |   \ |
    / \                    |    B|
   x   x                   +-----+
```

* **Sin patrón:** `A x B x x` (3 centinelas)
* **Con patrón:** `d A B` (1 centinela)

---

### 8. Patrón `R(k)` (cadena hacia la derecha)
Elimina los `x` izquierdos dispersos de $k$ nodos encadenados por la derecha. A partir del hijo derecho del $k$-ésimo nodo, la lectura continúa con normalidad (en este ejemplo, `D`).

```text
Solo x:                 Con patrón R(3):

 A                       +---------+
/ \                 R(3) | A       |
x   B                    |  \      |
   / \                   |   B     |
  x   C                  |    \    |
     / \                 |     C   |
    x   D                +-----\---+
       / \                      \
      x   x                      D
                                / \
                               x   x
```

* **Sin patrón:** `A x B x C x D x x` (5 centinelas)
* **Solo con `R(3)`:** `R(3) A B C D x x` (los 3 `x` izquierdos de `A, B, C` pasan a `R(3)`)
* **Combinado con `EOF`:** `R(3) A B C D` (solo `R(3)` para todo el árbol)