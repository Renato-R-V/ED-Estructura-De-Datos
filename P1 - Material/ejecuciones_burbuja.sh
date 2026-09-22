#!/bin/sh

inicio=100
fin=1000000
incremento=100
ejecutable=burbuja
salida=tiempos_burbuja.dat

i=$inicio
: > "$salida"

while [ "$i" -le "$fin" ]; do
    ./"$ejecutable" "$i" 10000 >> "$salida"
    i=$((i + incremento))
done