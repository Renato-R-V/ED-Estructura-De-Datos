# ED-Estructura-De-Datos

## Práctica final de Estructura de Datos

Implementamos en C++ un sistema de gestión de matrículas universitarias. El programa permite dar de alta y de baja estudiantes y asignaturas, matricular y desmatricular alumnos, y consultar las matrículas en ambos sentidos. La ampliación guarda las notas por curso académico y muestra las mejores calificaciones de cada asignatura. [Memoria de la práctica](practicas/P4_practicaFinal/P4-docu.pdf)

### Gestión de estudiantes, asignaturas y matrículas

`Estudiante` se identifica por su ID y `Asignatura` por su código. `SistemaMatriculas` gestiona las altas, las bajas y las consultas con los siguientes contenedores de la STL.

| Contenedor | Qué guarda | Para qué sirve |
| --- | --- | --- |
| `std::map<std::string, Estudiante>` | Un estudiante por ID | Buscar y listar estudiantes en orden de ID. |
| `std::set<Asignatura>` | Una asignatura por código | Mantener el catálogo ordenado y evitar códigos duplicados. |
| `std::map<Asignatura, std::set<Estudiante>>` | El conjunto de alumnos de cada asignatura | Localizar el grupo por código y evitar matrículas duplicadas. |

![UML de la parte obligatoria con Estudiante, Asignatura y SistemaMatriculas](practicas/P4_practicaFinal/UML2.jpeg)

`estudiantesPorAsignatura` busca un grupo y muestra a sus alumnos en orden de ID. `consultarMatriculasEstudiante` recorre los grupos y devuelve las asignaturas en las que figura el alumno. Las bajas de estudiantes y asignaturas retiran sus matrículas activas.

![Mapa que asocia cada asignatura con su conjunto de estudiantes matriculados](practicas/P4_practicaFinal/map%26set.png)

### Cursos y matrículas de honor

`SistemaMatriculas` guarda los cursos por año. Cada `CursoAcademico` agrupa sus notas en un acta con dos claves, primero el estudiante y después la asignatura. Para registrar una nota de 0 a 10, el sistema comprueba que existe el curso y que el alumno tiene una matrícula activa en la asignatura.

![UML de la ampliación con CursoAcademico y sus actas](practicas/P4_practicaFinal/UML3.jpeg)

`otorgarMatriculasHonor` usa una `std::priority_queue` sobre un `std::vector` para mostrar hasta `k` ganadores. Cada candidato contiene la nota y un puntero al estudiante del acta, del que se obtienen el ID y el nombre.

1. `push()` incorpora a cada estudiante con nota en la asignatura del curso indicado.
2. `top()` consulta al candidato con la nota más alta en `O(1)`. Si hay empate, tiene prioridad el ID menor.
3. `pop()` retira al candidato en `O(log n)`, donde `n` es el tamaño de la cola. La consulta y la extracción se repiten hasta mostrar `k` ganadores o vaciar la cola.

![Montículo máximo de candidatos y su representación en un vector](practicas/P4_practicaFinal/APO-MAX.jpeg)

<details>
<summary>Inserción y extracción en el montículo</summary>

![Push inserta un candidato al final del vector y lo hace subir hasta su posición](practicas/P4_practicaFinal/push.jpeg)

![Pop retira la raíz y reajusta el montículo hacia abajo](practicas/P4_practicaFinal/pop.jpeg)

</details>

### Compilar y ejecutar la práctica

Desde la raíz del repositorio, con un compilador compatible con C++11.

```bash
cd practicas/P4_practicaFinal
make
```

`./main` ejecuta la demostración con Ana y Luis. `./menuInteractivo` abre el menú de consola.

Las opciones `11` y `12` cargan estudiantes y asignaturas. Pulsa Intro al pedir la ruta para usar `datos/estudiantes.txt` o `datos/asignaturas.txt` desde el directorio de la práctica. También puedes indicar la ruta de otro fichero con una fila `clave,nombre` por registro. Usa las opciones `7` y `8` para ver qué registros se han cargado. [Código del menú](practicas/P4_practicaFinal/src/MenuInteractivo.cpp)
