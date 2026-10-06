# 4 en raya

Juego 4 en raya por consola, organizado en varios TDAs:

| TDA       | Qué representa                                  |
|-----------|-------------------------------------------------|
| `Ficha`   | Contenido de una casilla (vacía, roja, amarilla)|
| `Tablero` | Rejilla 6x7 con gravedad                        |
| `Jugador` | Nombre, ficha, victorias; humano o automático   |
| `Juego`   | Reglas: turnos, victoria, empate                |

Cada `.h` en `include/` documenta (Doxygen) el TDA, su **invariante**, su
**función de abstracción** y las **pre/postcondiciones** de cada operación.

## Estructura

    include/   Cabeceras (.h): especificación de los TDAs
    src/       Implementaciones (.cpp)
    Makefile

## Uso

    make          # compila
    make run      # juega
    make test     # ejecuta los tests de los ejercicios
    make doc      # documentación en doc/html/index.html (requiere doxygen)
    make clean    # limpia

## Ejercicios

Busca los `TODO` en `src/` (lee antes la documentación en `include/`):

1. `Tablero::hayDiagonal` — detectar cuatro en raya en diagonal.
2. `Tablero::quitar` — retirar la última ficha de una columna.
3. `Jugador::elegirColumnaAuto` — que la máquina gane si puede y bloquee al rival.

Comprueba tus soluciones con `make test`.

## Ampliaciones (opcionales)

- Añadir `Juego::deshacer()` usando `Tablero::quitar`.
- Tablero de tamaño configurable.
- Guardar el marcador en un fichero.
