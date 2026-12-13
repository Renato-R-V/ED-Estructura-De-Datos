Práctica final de Estructuras de Datos, curso 2026-2027
Sistema de gestión de matrículas universitarias

Qué se ha hecho y cómo

El programa gestiona estudiantes, asignaturas y matrículas. Permite dar de alta
y de baja estudiantes, crear y eliminar asignaturas, matricular y desmatricular
a un estudiante y consultar las matrículas en ambos sentidos. La baja de un
estudiante o la eliminación de una asignatura retira sus matrículas activas.

SistemaMatriculas usa un std::map para localizar a cada estudiante por ID y un
std::set para mantener el catálogo de asignaturas ordenado por código. Un
std::map relaciona cada asignatura con un std::set de inscritos. Los criterios
de comparación por ID y por código mantienen el orden y evitan duplicados.

La ampliación guarda las notas por curso académico. Una std::priority_queue
sobre std::vector permite mostrar las mejores notas de una asignatura. En caso
de empate, tiene prioridad el estudiante con el ID menor.

Compilación y uso

Ejecutar make en el directorio principal. Se necesita un compilador C++11.
./main ejecuta el ejemplo con Ana y Luis. ./menuInteractivo abre el menú.
Las opciones 11 y 12 cargan estudiantes y asignaturas desde un fichero.
Al pulsar Intro al pedir la ruta se usan los ficheros de ejemplo de datos/.
Cada fila sigue el formato clave,nombre. Las opciones 7 y 8 muestran los
listados y la opción 0 cierra el programa.

P4-docu.pdf contiene la memoria. P4-docu.tex y las imágenes permiten
recompilarla con pdflatex. Para generar la documentación técnica del código,
ejecutar doxygen Doxyfile y abrir doc/html/index.html.

Eficiencia y escalabilidad

Las búsquedas e inserciones por clave en map y set cuestan O(log n) para
n elementos en el contenedor. Al matricular, se busca el ID del estudiante y
el código de la asignatura, se localiza el grupo y se inserta en el set de ese
grupo. El conjunto que controla la duplicidad tiene el tamaño del grupo.
Listar estudiantes o asignaturas cuesta un tiempo lineal en el número de
elementos mostrados porque los contenedores ya mantienen su orden.

Consultar todas las asignaturas de un alumno requiere recorrer los grupos y
buscar el ID en cada conjunto de inscritos. Así, esa consulta crece con el
número de grupos recorridos y con el tamaño de cada grupo. Dar de baja a
un estudiante también recorre los grupos para retirar sus matrículas activas.

Pruebas realizadas

Para los casos siguientes, se arranca el menú y se cargan los ficheros de
ejemplo con las opciones 11 y 12. Se usan IDs y códigos de esos ficheros.

1. Listados completos y ordenados. Las opciones 7 y 8 muestran E01 antes de
   E02, y ED antes de MP, aunque los ficheros los contienen en orden inverso.
2. Matrícula repetida. Se intenta matricular dos veces a E01 en ED mediante
   la opción 5. El segundo intento se rechaza y el listado del grupo ED
   muestra a E01 una sola vez.
3. Datos inexistentes. Se consulta al estudiante E99 con la opción 9 y un
   código de asignatura inexistente con la opción 10. En ambos casos se
   informa de que el dato no existe y el menú sigue disponible.
4. Baja con matrículas activas. Se matricula a E01 en ED y MP y a E02 en ED.
   Al dar de baja a E01 con la opción 2, desaparece de ambos grupos y E02
   sigue matriculado en ED.
5. Matrículas de honor. Con E01 y E02 inscritos en ED, se crea el curso
   2026-27 y se registran notas de 9.5 y 9.8 respectivamente. Al solicitar
   una matrícula de honor para ED, aparece E02. Una nota mayor que 10
   se rechaza.

No se detectaron fallos en los casos comprobados. Los datos se mantienen
en memoria durante la sesión. Los ficheros de entrada sirven para cargar
estudiantes y asignaturas.

Reparto del equipo

- Francisco Javier Fernández Herrera y Alberto Villalobos Pérez trabajaron
  en la parte obligatoria, con las clases Asignatura, Estudiante y
  SistemaMatriculas, y en el ejemplo de uso de src/main.cpp.
- Renato Ramírez Vida trabajó en la parte opcional, con CursoAcademico y la
  selección de matrículas de honor, y en la memoria de la práctica.

Uso de IA

- Para la parte obligatoria, el registro del equipo recoge ayuda de IA para
  revisar el diseño, corregir errores e indentar el código. Para la parte
  opcional, recoge apoyo en correcciones puntuales, simplificación e
  indentación, y en la preparación del texto en LaTeX. El registro no
  identifica el modelo de esas ayudas anteriores.
- Codex (OpenAI) implementó el menú y la carga desde ficheros reutilizando
  las clases existentes, preparó los datos de ejemplo y el Makefile con
  dos ejecutables, y ayudó a comprobar los casos de prueba y los límites
  de las notas. También completó las anotaciones de Doxygen, ajustó la
  memoria y preparó este readme y el paquete para que se puedan reproducir
  la compilación, la documentación y las comprobaciones.
- Se usó Nano Banana para convertir los dibujos en papel en gráficos
  para la memoria.

Referencias

- Universidad de Granada, DECSAI. Guion de la práctica final «Sistema de
  gestión de matrículas universitarias», curso 2026-2027.
- Antonio Manjavacas. Presentación de la práctica final «Sistema de gestión
  de matrículas universitarias», curso 2026-2027.
- P4-docu.pdf. Memoria del equipo con los diagramas y la justificación del
  diseño obligatorio y de la ampliación.
