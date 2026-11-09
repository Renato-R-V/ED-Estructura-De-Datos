# Ejercicios prácticos de sets y maps

Los 10 ejercicios distintos de las páginas físicas 1–36 de
[6.2-ej-set&map.pdf](../6.2-ej-set&map.pdf), con el enunciado y sus ejemplos
en un comentario inicial. Cada archivo contiene únicamente los `#include`
de los tipos del enunciado, `using namespace std;` y un `main` vacío.
Las funciones solicitadas aparecen dentro del comentario para que puedas
escribirlas desde cero.

| Ejercicio | Archivo | Enunciado | Desarrollo en el PDF |
|---|---|---:|---:|
| 1. Mapeo de frecuencias y posiciones | [01_esta_en_conjunto.cpp](./01_esta_en_conjunto.cpp) | 2 | 3–5 |
| 2. Subconjuntos propios consecutivos | [02_subconjunto_propio.cpp](./02_subconjunto_propio.cpp) | 6 | 7–9 |
| 3. Cobertura de pares combinatorios | [03_contiene_parejas.cpp](./03_contiene_parejas.cpp) | 10 | 11–12 |
| 4. Filtrado avanzado de maps | [04_corta_map.cpp](./04_corta_map.cpp) | 13 | 14–15 |
| 5. Conteo de ocurrencias simples | [05_contar.cpp](./05_contar.cpp) | 16 | 17–18 |
| 6. Intersección global | [06_en_todos.cpp](./06_en_todos.cpp) | 19 | 20–21 |
| 7. El conjunto más conectado | [07_mas_conectado.cpp](./07_mas_conectado.cpp) | 22 | 23–25 |
| 8. Extracción por frecuencia exacta | [08_solo_en_2.cpp](./08_solo_en_2.cpp) | 26 | 27–28 |
| 9. Fusión de diccionarios | [09_union_diccionarios.cpp](./09_union_diccionarios.cpp) | 29 | 30–31 |
| 10. Suma constante | [10_tiene_suma_constante.cpp](./10_tiene_suma_constante.cpp) | 32 | 33–35 |

La página 1 es la portada de los ejercicios prácticos y la 36 es la portada
de los test. Las páginas de desarrollo contienen soluciones, funciones
auxiliares y programas de demostración de esos mismos ejercicios; no son
ejercicios adicionales. No se han copiado las soluciones ni las pistas
algorítmicas, incluida la sección «Una idea» del ejercicio 10.

## Criterio de transcripción

- Los 10 ejercicios tienen un enunciado explícito: no ha sido necesario
  reconstruir ejercicios implícitos. Se han normalizado la puntuación y la
  notación de los ejemplos, conservando sus datos y requisitos.
- En el ejercicio 1 se usa el vector del texto del enunciado. El pequeño
  dibujo superior de la página 2 muestra otro contenido para `v[1]`. El
  resultado transcrito corresponde al vector completo y se presenta en
  orden de clave.
- En el ejercicio 9 parte de la firma está tapada en la página 29; se ha
  contrastado con la firma visible de la página 30, que recibe los dos maps
  por referencia. Se ha conservado el nombre `Union`, con mayúscula inicial.
- En los ejercicios 6 y 10 se conserva la firma del enunciado aunque la
  diapositiva de solución use, respectivamente, una referencia constante y
  un parámetro por valor. Son diferencias de firma, no ejercicios nuevos.
- Para el ejercicio 10, el caso del subconjunto vacío se aclara conforme a
  la página 33. El enunciado habla de enteros sin restringirlos a positivos.
- Los enunciados no especifican todos los casos límite, por ejemplo el
  vector vacío en los ejercicios 6 y 7 o si los contenedores de salida de
  los ejercicios 1, 5 y 8 ya contienen datos. Esos contratos quedan a tu
  elección al practicar; no se han añadido restricciones al original.

Cada archivo es un programa independiente. Añade las cabeceras que necesite
tu implementación y trabaja con uno cada vez.
