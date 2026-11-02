# Reto 2: TDA lineales

Se especifican los tipos `pila_doble<T>` y `vector_de_colas<T>`, indicando su representación, interfaz y contratos

> para resolver este trabajo me he inspirado del codigo de la diapositivas 4.2-STL-lin.pdf que contiene la implementacion de pilaocola

## 1. TDA `pila_doble<T>`

### 1.1. Definición del tipo abstracto

Una pila doble contiene dos pilas independientes de elementos de tipo `T`, identificadas por `0` y `1`.  
Ambas siguen la política LIFO.

Su valor abstracto es el par:

```text
P = (P0, P1)
```

Insertar o eliminar en una pila no altera el contenido ni el orden de la otra.

### 1.2. Representación eficiente

Se utiliza un único `std::vector<T>` y dos contadores:

```cpp
std::vector<T> datos;
std::size_t usados[2];
```

Se define `N = datos.size()`. (el size hace como de capacity de las 2 juntas)  
usados[1] & usados[0] hace como se size de cada una. 

Siguiendo la numeración de la presentación:

- La pila `1` empieza en la posición `0` y crece hacia la derecha.
- La pila `0` empieza en la posición `N - 1` y crece hacia la izquierda.
- El espacio libre queda entre las dos pilas y lo puede utilizar cualquiera de ellas.

Ejemplo con `N = 8`, `usados[1] = 3` y `usados[0] = 2`:

```text
Índice:       0    1    2    3    4    5    6    7
datos:      [10] [20] [30] [ ]  [ ]  [ ]  [50] [40]
             fondo   cima                cima fondo
             pila 1 →                   ← pila 0

P1 = <10, 20, 30>
P0 = <40, 50>
```

### 1.3. Invariante de representación

Una representación es válida si cumple:

```text
N >= 1
0 <= usados[0] <= N
0 <= usados[1] <= N
usados[0] + usados[1] <= N
```

Además:

1. Los elementos de la pila `1` ocupan consecutivamente el extremo izquierdo.
2. Los elementos de la pila `0` ocupan consecutivamente el extremo derecho.
3. Las dos zonas ocupadas no se solapan.
4. Las casillas situadas entre ambas zonas no forman parte del valor abstracto; su contenido se ignora.

El estado inicial tiene ambos contadores a cero. El vector está lleno cuando `usados[0] + usados[1] == N`, aunque una de las pilas pueda estar vacía.

### 1.4. Función de abstracción

Para una representación válida:

```text
FA(datos, usados) = (P0, P1)

P0 = <datos[N-1], datos[N-2], ..., datos[N-usados[0]]>
P1 = <datos[0], datos[1], ..., datos[usados[1]-1]>
```

Si `usados[i] == 0`, se interpreta `Pi = <>`. Las secuencias se leen desde el fondo hasta la cima; por eso la pila `0` se interpreta recorriendo índices decrecientes.

### 1.5. Especificación sintáctica

```cpp
#include <cstddef>
#include <vector>

template <class T>
class pila_doble {
private:
    std::vector<T> datos;
    std::size_t usados[2];

public:
    pila_doble(std::size_t capacidad_inicial = 10);
    pila_doble(const pila_doble<T>& orig);
    pila_doble<T>& operator=(const pila_doble<T>& orig);
    ~pila_doble();

    void push(int numpila, const T& elem);
    void pop(int numpila);
    T top(int numpila) const;

    bool empty(int numpila) const;
    std::size_t size(int numpila) const;
    std::size_t capacity() const;
};
```

`numpila` identifica la pila afectada.
`top` devuelve una copia de la cima.

### 1.6. Especificación semántica


```cpp
template <class T>
class pila_doble {
private:
    std::vector<T> datos;
    std::size_t usados[2];

public:
    /**
     * @brief Crea dos pilas vacías con una capacidad inicial compartida.
     * @param capacidad_inicial Número de casillas del vector; debe ser >= 1.
     * @post P0 y P1 están vacías y ambos contadores valen cero.
     */
    pila_doble(std::size_t capacidad_inicial = 10);

    /**
     * @brief Construye una copia independiente de otra pila doble.
     * @param otra Objeto válido que se va a copiar.
     * @post Conserva las dos secuencias y la capacidad de otra; otra no cambia.
     */
    pila_doble(const pila_doble<T>& otra);

    /**
     * @brief Reemplaza el contenido de este objeto por una copia de otra.
     * @param otra Objeto válido que se va a copiar.
     * @return Referencia a este objeto.
     * @post El destino tiene las secuencias y capacidad de otra; otra no cambia.
     */
    pila_doble<T>& operator=(const pila_doble<T>& otra);

    /** @brief Destruye el objeto y libera los recursos que administra. */
    ~pila_doble();

    /**
     * @brief Inserta un elemento en la cima de la pila indicada.
     * @param numpila Índice de pila: 0 o 1.
     * @param elem Elemento que se inserta.
     * @pre numpila es 0 o 1.
     * @post Aumenta en uno el tamaño de esa pila; la otra no cambia.
     *       Si no hay casillas libres, se amplía el vector conservando los datos.
     */
    void push(int numpila, const T& elem);

    /**
     * @brief Elimina la cima de la pila indicada.
     * @param numpila Índice de pila: 0 o 1.
     * @pre numpila es 0 o 1 y la pila no está vacía.
     * @post Disminuye en uno el tamaño de esa pila; la otra no cambia.
     */
    void pop(int numpila);

    /**
     * @brief Consulta la cima de la pila indicada.
     * @param numpila Índice de pila: 0 o 1.
     * @return Una copia del elemento que está en la cima.
     * @pre numpila es 0 o 1 y la pila no está vacía.
     * @post El objeto no cambia.
     */
    T top(int numpila) const;

    /**
     * @brief Comprueba si la pila indicada está vacía.
     * @param numpila Índice de pila: 0 o 1.
     * @return true si y solo si su tamaño es cero.
     * @pre numpila es 0 o 1.
     * @post El objeto no cambia.
     */
    bool empty(int numpila) const;

    /**
     * @brief Obtiene el número de elementos de la pila indicada.
     * @param numpila Índice de pila: 0 o 1.
     * @return Número de elementos de esa pila.
     * @pre numpila es 0 o 1.
     * @post El objeto no cambia.
     */
    std::size_t size(int numpila) const;

    /**
     * @brief Obtiene la capacidad total compartida por las dos pilas.
     * @return Número de casillas del vector compartido.
     * @post El objeto no cambia.
     */
    std::size_t capacity() const;
};
```

Todas las operaciones que terminan normalmente conservan el invariante de representación, salvo el destructor, que termina la vida del objeto.

### 1.7. Gestión de las cimas y del crecimiento

> este apartado forma parte de la implementacion, y la IA me ha ayudado a completarlo.

La realización de las operaciones sobre la representación es la siguiente:

| Operación | Cambio interno |
|---|---|
| `push(1, elem)` con espacio | Escribir en `datos[usados[1]]` e incrementar `usados[1]`. |
| `push(0, elem)` con espacio | Escribir en `datos[N - usados[0] - 1]` e incrementar `usados[0]`. |
| `pop(1)` | Decrementar `usados[1]`. |
| `pop(0)` | Decrementar `usados[0]`. |

El borrado es lógico. (solo desplazamos y que ya despues se sobreescriba)

Para la ampliacion de memoria, cuando se supera la capacidad, haremos uso de un vector auxiliar 2N para poder hacer la transicion al doble de la capacidad.

### 1.8. Eficiencia

> este apartado apartado ha sido correguido por la IA

| Operación | Coste temporal |
|---|---|
| Constructor con `N` casillas | `O(N)` |
| `top`, `pop`, `empty`, `size`, `capacity` | `O(1)` |
| `push` sin ampliación | `O(1)` |
| `push` con ampliación | `O(N)` |
| `push` amortizado con duplicación de capacidad | `O(1)` |
| Constructor de copia | `O(N)` |
| Asignación | `O(N_origen + N_destino)` como cota superior |
| Destructor | `O(N)` como cota superior |

## 2. TDA `vector_de_colas<T>`

### 2.1. Definición del tipo abstracto

Un `vector_de_colas<T>` almacena `k` colas independientes, identificadas por los índices `0, 1, ..., k - 1`.

Su valor abstracto es:

```text
C = <C0, C1, ..., C(k-1)>
```

Cada `Ci` es una secuencia de elementos de tipo `T`, escrita desde el frente hasta el fondo.  
Se sigue la política FIFO.

### 2.2. Representación

Utilizé directamente la estructura propuesta en la presentación:

```cpp
std::vector<std::queue<T>> colas;
```

El vector exterior tiene `k` posiciones y cada posición contiene una cola. El acceso a la cola `i` se realiza mediante `colas[i]`.

### 2.3. Invariante de representación

Una representación es válida si:

1. `colas.size() == k`, con `k >= 0`, y todos los índices de las colas son representables mediante `int`.
2. Cada `colas[i]`, para `0 <= i < k`, es una cola válida de elementos de tipo `T`.
3. El orden de cada cola coincide con su orden FIFO: frente primero y fondo al final.
4. Las colas son contenedores independientes: insertar o extraer en una no cambia las demás.

La validez interna de cada cola se delega en `std::queue<T>`. No es necesario mantener manualmente punteros al frente o al fondo.

### 2.4. Función de abstracción

```text
FA(colas) = <C0, C1, ..., C(k-1)>
```

Cada `Ci` es la secuencia de valores almacenados en `colas[i]`, desde su frente hasta su fondo. Si `colas[i]` está vacía, `Ci = <>`.


### 2.5. Especificación sintáctica

```cpp
#include <cstddef>
#include <queue>
#include <vector>

template <class T>
class vector_de_colas {
private:
    std::vector<std::queue<T>> colas;

public:
    vector_de_colas(std::size_t k = 0);
    vector_de_colas(const vector_de_colas<T>& orig);
    vector_de_colas<T>& operator=(const vector_de_colas<T>& orig);
    ~vector_de_colas();

    void push(int numcola, const T& elem);
    void pop(int numcola);
    T front(int numcola) const;
    T back(int numcola) const;

    bool empty(int numcola) const;
    std::size_t size(int numcola) const;
    std::size_t num_colas() const;
};
```


### 2.6. Especificación semántica

En los contratos, `i = numcola`. Un índice válido cumple `0 <= i < k`.

```cpp
template <class T>
class vector_de_colas {
private:
    std::vector<std::queue<T>> colas;

public:
    /**
     * @brief Crea un vector con k colas vacías.
     * @param k Número de colas; los índices deben poder representarse como int.
     * @post Hay exactamente k colas y todas están vacías.
     */
    vector_de_colas(std::size_t k = 0);

    /**
     * @brief Construye una copia independiente de otro vector de colas.
     * @param otra Objeto válido que se va a copiar.
     * @post Tiene el mismo número de colas y las mismas secuencias; otra no cambia.
     */
    vector_de_colas(const vector_de_colas<T>& otra);

    /**
     * @brief Reemplaza este objeto por una copia de otro.
     * @param otra Objeto válido que se va a copiar.
     * @return Referencia a este objeto.
     * @post El destino tiene el número de colas y contenidos de otra; otra no cambia.
     */
    vector_de_colas<T>& operator=(const vector_de_colas<T>& otra);

    /** @brief Destruye las colas y los recursos que administra el objeto. */
    ~vector_de_colas();

    /**
     * @brief Añade un elemento al fondo de la cola indicada.
     * @param numcola Índice de la cola.
     * @param elem Elemento que se añade.
     * @pre 0 <= numcola < k.
     * @post Añade elem al final de esa cola; las demás colas no cambian.
     */
    void push(int numcola, const T& elem);

    /**
     * @brief Elimina el elemento del frente de la cola indicada.
     * @param numcola Índice de la cola.
     * @pre 0 <= numcola < k y la cola no está vacía.
     * @post Elimina el frente y reduce en uno el tamaño de esa cola.
     */
    void pop(int numcola);

    /**
     * @brief Consulta el elemento del frente de la cola indicada.
     * @param numcola Índice de la cola.
     * @return Una copia del primer elemento de la cola.
     * @pre 0 <= numcola < k y la cola no está vacía.
     * @post El objeto no cambia.
     */
    T front(int numcola) const;

    /**
     * @brief Consulta el elemento del fondo de la cola indicada.
     * @param numcola Índice de la cola.
     * @return Una copia del último elemento de la cola.
     * @pre 0 <= numcola < k y la cola no está vacía.
     * @post El objeto no cambia.
     */
    T back(int numcola) const;

    /**
     * @brief Comprueba si la cola indicada está vacía.
     * @param numcola Índice de la cola.
     * @return true si y solo si no contiene elementos.
     * @pre 0 <= numcola < k.
     * @post El objeto no cambia.
     */
    bool empty(int numcola) const;

    /**
     * @brief Obtiene el número de elementos de la cola indicada.
     * @param numcola Índice de la cola.
     * @return Número de elementos de esa cola.
     * @pre 0 <= numcola < k.
     * @post El objeto no cambia.
     */
    std::size_t size(int numcola) const;

    /**
     * @brief Obtiene el número total de colas, incluidas las vacías.
     * @return Número de colas del vector.
     * @post El objeto no cambia.
     */
    std::size_t num_colas() const;
};
```


### 2.7. Correspondencia con la representación

> esto forma parte de la implementacion, y la IA me ha ayudado a completarlo.

| Operación pública | Operación sobre la representación |
|---|---|
| Construcción con `k` | Crear `colas` con `k` colas vacías. |
| `push(i, elem)` | `colas[i].push(elem)` |
| `pop(i)` | `colas[i].pop()` |
| `front(i)` | Consultar `colas[i].front()` y devolver una copia. |
| `back(i)` | Consultar `colas[i].back()` y devolver una copia. |
| `empty(i)` | `colas[i].empty()` |
| `size(i)` | `colas[i].size()` |
| `num_colas()` | `colas.size()` |

No se utiliza `erase` sobre el vector exterior al desencolar: eso eliminaría una cola completa y desplazaría los índices de las siguientes.

### 2.8. Propiedades y eficiencia

> este apartado ha sido correguido por la IA

| Operación | Coste temporal |
|---|---|
| Constructor con `k` colas vacías | `O(k)` |
| `push`, `pop`, `front`, `back`, `empty`, `size`, `num_colas` | `O(1)` |
| Constructor de copia | `O(k + M)` |
| Asignación | `O(k_origen + M_origen + k_destino + M_destino)` como cota superior |
| Destructor | `O(k + M)` como cota superior |

El espacio total es `O(k + M)`: se almacenan `k` objetos cola y sus `M` elementos.
