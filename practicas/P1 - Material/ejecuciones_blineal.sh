#!/bin/sh

inicio=100
fin=1000000
incremento=100
ejecutable=busqueda_lineal
salida=tiempos_busqueda.dat

i=$inicio
: > "$salida"

while [ "$i" -le "$fin" ]; do
    ./"$ejecutable" "$i" 10000 >> "$salida"
    i=$((i + incremento))
done