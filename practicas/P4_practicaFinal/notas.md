Para la parte Opcional 
- vamos a hacer un sistema de Mejor Expediente
    - este depende de la nota por ello vamos a añadir
    - los 3 mejores de la asignatura se llevan la matricula

Vamos a intentar aplicar el diseño real y no lo más fácil, por ello vamos a trabajar con
- std::map<Asignatura, std::map<Estudiante, double>> matriculas;

- en vez de usar el atributo notaMedia en estudiante
    - simplificaria mucho la implementacion