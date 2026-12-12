SistemaMatriculas gestiona las matrículas activas. 
- Al calificar, comprueba que el alumno esté matriculado y guarda la nota en el CursoAcademico del año indicado. 
- Al pedir las matrículas de honor, busca ese curso en cursos y le pasa la asignatura y el límite de matriculas.

Eleccion de:
std::map<Estudiante, std::map<Asignatura, double>> actas;

Encaja con calificar:
- primero se busca al estudiante 
    - luego su asignatura para actualizar la nota.

actas representa una relación estudiante → asignaturas → nota:

- es el mejor diseño para recorrer todos los estudiantes, pudiendo comprobar algo(nota) de una misma asignatura.
- no es tan rapida para recorrer todas las asignaturas para comprobar algo de un mismo estudiante

OtorgarMatriculasHonor
- Muestra hasta limite estudiantes con las mejores notas de una asignatura en ese curso. Solo participan quienes tienen nota registrada.
- Ordena de mayor a menor nota. Si hay empate, prioriza el ID menor.

Candidato 
- la clase local usada para resolver OtorgarMatriculasHonor
- Agrupa la nota de esa asignatura y un puntero al estudiante del acta.
- El puntero permite consultar el ID y el nombre del estudiante original.

---

La priority_queue de CursoAcademico.cpp 
con APO-MAX

- top() consulta al mejor candidato disponible
- pop() lo retira. 

Se repite hasta mostrar cinco ganadores o vaciar la cola.

- razones porque priority queue es el mejor diseño:
    - La operación central es sacar al mejor candidato repetidamente. 
        - top() lo consulta en O(1)
        - pop() lo retira en O(log n).

- usar priority queue es mejor en este caso que usar un set porque: 
    - Basta con tener el máximo accesible
        - un set mantendira todos ordenados, eso no nos intersa
    - tampoco hacer borrados concretos (ej: un estudiante se copia y hay que quitarlo de candidato) es algo que se preve que ocurra muy frecuentemente
    - como priority_queue es un adaptador de contenedor (en este caso vector - memoria contigua) organizandolo en un monticulo/heap hara menos asignaciones de memoria que haria si fuera un set (porque set va por nodos - memoria dispersa)