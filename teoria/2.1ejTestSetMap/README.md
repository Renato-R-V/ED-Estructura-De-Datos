# Test de set, multiset, map y multimap

- [Test de teoría: 50 preguntas](./test_teoria_50.pdf), basado en las 90 páginas de [6.0-NOlineales.pdf](../6.0-NOlineales.pdf). Incluye hoja de respuestas, cuatro opciones por pregunta, una única respuesta correcta y solucionario razonado al final, con referencias a las diapositivas.
- [Los 7 test originales en limpio](./test_originales.pdf), extraídos de las páginas físicas 36–57 de [6.2-ej-set&map.pdf](../6.2-ej-set&map.pdf). Las soluciones están al final. Se aclaran la pregunta con dos opciones correctas y la ambigüedad del intercambio de iteradores.
- Fuentes editables: [test de 50 preguntas](./test_teoria_50.tex) y [test originales](./test_originales.tex).
- [Las 10 plantillas de ejercicios prácticos](../2.2ejExSetMap/README.md) están en la carpeta contigua, con enunciados completos y sin implementar.

El test nuevo utiliza C++17 y combina trazas de código, casos límite y errores conceptuales habituales. Tiempo orientativo: 90 minutos. Para autoevaluarte sin penalización: aciertos / 5. Las páginas citadas son las páginas físicas del PDF de teoría.

## Cobertura del test nuevo

| Contenido | Preguntas |
|---|---|
| Elección de estructuras, garantías, cabeceras y parámetros de plantilla | 1–3, 27, 35, 47, 49 |
| Comparadores, equivalencia, cadenas C y orden descendente | 5–8, 10, 17, 28, 36, 44, 50 |
| Constructores, copia, asignación, capacidad, limpieza, intercambio y destrucción | 8–9, 14, 23, 26–27 |
| Iteradores bidireccionales, recorrido inverso, centinelas y claves inmutables | 4, 10, 13–15, 19, 21–22, 34–35, 46 |
| Inserción, emplace y tratamiento de duplicados | 5, 11–12, 27–28, 37–39, 42–44, 47, 49 |
| Búsqueda, count y complejidad | 2, 15–18, 27, 30–34, 39 |
| lower_bound, upper_bound, equal_range y rangos semiabiertos | 8, 16–20, 30–32, 48, 50 |
| Borrado por clave, posición y rango; borrado durante un recorrido | 8, 13, 19–22, 29, 32–33, 46, 50 |
| Comparación lexicográfica de contenedores | 24, 45 |
| Inclusión de pares y partición de conjuntos | 25–26 |
| map: claves y valores, operator[], at, const y construcción por defecto | 35–44 |
| multimap: parejas idénticas, inserción y grupos de claves | 1, 47–50 |

## Precisiones sobre las diapositivas

Las respuestas siguen las reglas de C++17. El solucionario explica las diferencias cuando una diapositiva contiene una errata o una simplificación:

- El árbol rojo-negro es una implementación habitual, no una exigencia del estándar.
- `end()` no apunta al último elemento y no se desreferencia.
- `find` no garantiza el primer elemento equivalente en los contenedores múltiples.
- Un `equal_range` vacío puede estar al principio o en medio del contenedor, no necesariamente en `end()`.
- `count` de `set` y `map` es logarítmico; contar o borrar las coincidencias de un contenedor múltiple puede añadir un coste proporcional a su número.
- La lectura `m[k]` conserva un valor existente; la asignación `m[k] = v` lo cambia. `insert_or_assign` sí sobrescribe.
- `at` devuelve una referencia modificable si el mapa no es constante.
- El ejemplo de `Producto` necesita constructor en C++17; el ejemplo de copia de un conjunto descendente debe seguir el orden del destino; `!find(...)` no es una comprobación válida; las salidas de una partición no se vacían solas; y la distancia desde `begin()` cuenta desde cero.

Estas precisiones evitan aprender como reglas los errores de los ejemplos originales.
