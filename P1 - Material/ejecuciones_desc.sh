#!/bin/sh

inicio=100
fin=1000000
incremento=100
ejecutable=ejercicio_desc
salida=tiempos_ejercicio_desc.dat

i=$inicio
: > "$salida"

while [ "$i" -le "$fin" ]; do
    ./"$ejecutable" "$i" > "$salida"
    i=$((i + incremento))
done