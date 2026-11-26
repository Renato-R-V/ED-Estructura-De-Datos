
# TDAs
- me piden los siguientes TDAs (para crear) 

## TDA - Diccionario
TIENE QUE TENER 2 TIPOS DE IMPLEMENTACIONES 
- 1era IMPLEMENTACION
    - **ES una CLASES PLANTILLA**
    - El **tipo que representa** al Diccionario es una lista
        - q LISTAS para la representacion interna.
    - ej:
        - 1º para traducir (ej: español -> ingles)
        - 2º para buscar sus definiciones.

- 2da IMPLEMENTACION
    - **ES una SET de String**
    - SOLO almacena palabras "clave" sin informacion ninguna
    - nos puede servir si para ver si una palabra existe

## TDA - Guia de Teléfonos
- almacena -> pairs ( nombres , tlf )
- usaremos maps
    - q MAP para la representacion interna

---

en un diccionario:  
PLANTILLA
```c++
template <class T,class U>
struct data{
    T clave;            // nuestra clave
    list<U> info_asoci; // nuestra lista de datos de la clave
};
```

--> al estar usando objetos TENFO QUE DEFINIR MI CRITERIO DE ORDENACIÓN
--> vamos a modificar su "criterio de ordenacion" sobrecargando el operador< ya que es el que se aplica de default con el funtor less<>
--> clave estará ordenada de MENOR a MAYOR (less<>):

```c++
template <class T, class U>
bool operator< (const data<T,U> &d1,const data <T,U>&d2){
    if (d1.clave<d2.clave)
        return true;
    return false;
}
```

