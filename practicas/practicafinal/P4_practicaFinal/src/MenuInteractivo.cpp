/**
 * @file MenuInteractivo.cpp
 * @brief Menú de consola y carga de estudiantes y asignaturas desde ficheros.
 */
#include "MenuInteractivo.h"

#include "CursoAcademico.h"
#include "SistemaMatriculas.h"

#include <cstddef>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {

std::string recortar(const std::string& texto) {
    const char* espacios = " \t\r\n";
    const auto inicio = texto.find_first_not_of(espacios);
    if (inicio == std::string::npos) {
        return {};
    }

    const auto fin = texto.find_last_not_of(espacios);
    return texto.substr(inicio, fin - inicio + 1);
}

// Repite el campo si está vacío. El fin de la entrada cierra la sesión.
bool pedirTexto(const char* mensaje, std::string& texto) {
    std::cout << mensaje;
    while (std::getline(std::cin, texto)) {
        texto = recortar(texto);
        if (!texto.empty()) {
            return true;
        }
        std::cout << "El campo es obligatorio.\n" << mensaje;
    }
    return false;
}

template <typename Numero>
bool convertirNumero(const std::string& texto, Numero& numero) {
    std::istringstream entrada(texto);
    if (!(entrada >> numero)) {
        return false;
    }

    char sobrante;
    return !(entrada >> sobrante);
}

// Las dos cargas comparten el formato clave,nombre y la validación de filas.
template <typename Alta>
void cargarFichero(const char* rutaEjemplo, Alta darDeAlta) {
    std::cout << "Ruta del fichero (Intro para " << rutaEjemplo << "): ";
    std::string ruta;
    if (!std::getline(std::cin, ruta)) {
        return;
    }
    ruta = recortar(ruta);
    if (ruta.empty()) {
        ruta = rutaEjemplo;
    }

    std::ifstream fichero(ruta);
    if (!fichero) {
        std::cout << "No se pudo abrir el fichero " << ruta << ".\n";
        return;
    }

    std::string linea;
    std::size_t numeroLinea = 0;
    std::size_t cargados = 0;
    std::size_t omitidos = 0;
    while (std::getline(fichero, linea)) {
        ++numeroLinea;
        linea = recortar(linea);
        if (linea.empty()) {
            continue;
        }

        const auto separador = linea.find(',');
        const std::string clave = recortar(linea.substr(0, separador));
        const std::string nombre = separador == std::string::npos
            ? std::string{}
            : recortar(linea.substr(separador + 1));

        if (clave.empty() || nombre.empty()) {
            std::cout << "Línea " << numeroLinea << " inválida. Se esperaba clave,nombre.\n";
            ++omitidos;
        } else if (!darDeAlta(clave, nombre)) {
            std::cout << "Línea " << numeroLinea << " omitida. La clave " << clave << " ya existe.\n";
            ++omitidos;
        } else {
            ++cargados;
        }
    }

    if (fichero.bad() || !fichero.eof()) {
        std::cout << "Error al leer el fichero " << ruta << ".\n";
    }
    std::cout << "Registros cargados: " << cargados << ". Registros omitidos: " << omitidos << ".\n";
}

void mostrarMenu() {
    std::cout << "\nSistema de gestión de matrículas\n"
              << " 1. Dar de alta un estudiante\n"
              << " 2. Dar de baja un estudiante\n"
              << " 3. Crear una asignatura\n"
              << " 4. Eliminar una asignatura\n"
              << " 5. Matricular a un estudiante\n"
              << " 6. Desmatricular a un estudiante\n"
              << " 7. Listar estudiantes\n"
              << " 8. Listar asignaturas\n"
              << " 9. Consultar asignaturas de un estudiante\n"
              << "10. Consultar estudiantes de una asignatura\n"
              << "11. Cargar estudiantes desde un fichero\n"
              << "12. Cargar asignaturas desde un fichero\n"
              << "13. Crear un curso académico\n"
              << "14. Registrar una nota\n"
              << "15. Consultar matrículas de honor\n"
              << " 0. Salir\n";
}

} // namespace

void menuInteractivo() {
    SistemaMatriculas sistema;

    while (std::cin) {
        mostrarMenu();
        std::string entrada;
        if (!pedirTexto("Opción: ", entrada)) {
            return;
        }

        int opcion;
        if (!convertirNumero(entrada, opcion)) {
            std::cout << "Introduce un número del menú.\n";
            continue;
        }

        std::string id;
        std::string codigo;
        std::string nombre;
        std::string curso;

        switch (opcion) {
            case 0:
                return;
            case 1:
                if (!pedirTexto("ID del estudiante: ", id) || !pedirTexto("Nombre: ", nombre)) {
                    return;
                }
                std::cout << (sistema.altaEstudiante(id, nombre)
                    ? "Estudiante registrado.\n"
                    : "Ya existe un estudiante con ese ID.\n");
                break;
            case 2:
                if (!pedirTexto("ID del estudiante: ", id)) {
                    return;
                }
                std::cout << (sistema.bajaEstudiante(id)
                    ? "Estudiante dado de baja y matrículas retiradas.\n"
                    : "No existe un estudiante con ese ID.\n");
                break;
            case 3:
                if (!pedirTexto("Código de la asignatura: ", codigo) || !pedirTexto("Nombre: ", nombre)) {
                    return;
                }
                std::cout << (sistema.crearAsignatura(codigo, nombre)
                    ? "Asignatura creada.\n"
                    : "Ya existe una asignatura con ese código.\n");
                break;
            case 4:
                if (!pedirTexto("Código de la asignatura: ", codigo)) {
                    return;
                }
                std::cout << (sistema.eliminarAsignatura(codigo)
                    ? "Asignatura eliminada y matrículas retiradas.\n"
                    : "No existe una asignatura con ese código.\n");
                break;
            case 5:
                if (!pedirTexto("ID del estudiante: ", id) || !pedirTexto("Código de la asignatura: ", codigo)) {
                    return;
                }
                std::cout << (sistema.matricularEstudiante(id, codigo)
                    ? "Matrícula registrada.\n"
                    : "Comprueba el ID y el código, o si la matrícula ya existe.\n");
                break;
            case 6:
                if (!pedirTexto("ID del estudiante: ", id) || !pedirTexto("Código de la asignatura: ", codigo)) {
                    return;
                }
                std::cout << (sistema.desmatricularEstudiante(id, codigo)
                    ? "Matrícula retirada.\n"
                    : "No existe esa matrícula.\n");
                break;
            case 7:
                std::cout << "Estudiantes registrados\n";
                sistema.listarEstudiantesOrdenados();
                break;
            case 8:
                std::cout << "Asignaturas existentes\n";
                sistema.listarAsignaturas();
                break;
            case 9:
                if (!pedirTexto("ID del estudiante: ", id)) {
                    return;
                }
                try {
                    const auto asignaturas = sistema.consultarMatriculasEstudiante(id);
                    if (asignaturas.empty()) {
                        std::cout << "El estudiante no tiene matrículas activas.\n";
                    }
                    for (const auto& asignatura : asignaturas) {
                        std::cout << asignatura.getCodigo() << " - " << asignatura.getNombre() << '\n';
                    }
                } catch (const std::out_of_range& error) {
                    std::cout << error.what() << '\n';
                }
                break;
            case 10:
                if (!pedirTexto("Código de la asignatura: ", codigo)) {
                    return;
                }
                sistema.estudiantesPorAsignatura(codigo);
                break;
            case 11:
                cargarFichero("datos/estudiantes.txt",
                    [&sistema](const std::string& clave, const std::string& nombreRegistro) {
                        return sistema.altaEstudiante(clave, nombreRegistro);
                    });
                break;
            case 12:
                cargarFichero("datos/asignaturas.txt",
                    [&sistema](const std::string& clave, const std::string& nombreRegistro) {
                        return sistema.crearAsignatura(clave, nombreRegistro);
                    });
                break;
            case 13:
                if (!pedirTexto("Curso académico (por ejemplo, 2026-27): ", curso)) {
                    return;
                }
                std::cout << (sistema.crearCurso(curso) ? "Curso creado.\n" : "Ese curso ya existe.\n");
                break;
            case 14: {
                std::string textoNota;
                if (!pedirTexto("Curso académico: ", curso) || !pedirTexto("ID del estudiante: ", id)
                    || !pedirTexto("Código de la asignatura: ", codigo)
                    || !pedirTexto("Nota (de 0 a 10, con punto decimal): ", textoNota)) {
                    return;
                }

                double nota;
                if (!convertirNumero(textoNota, nota) || !CursoAcademico::esNotaValida(nota)) {
                    std::cout << "Introduce una nota válida entre 0 y 10.\n";
                    break;
                }

                std::cout << (sistema.calificarEstudiante(curso, id, codigo, nota)
                    ? "Nota registrada.\n"
                    : "Comprueba el curso y la matrícula del estudiante.\n");
                break;
            }
            case 15: {
                std::string textoLimite;
                if (!pedirTexto("Curso académico: ", curso) || !pedirTexto("Código de la asignatura: ", codigo)
                    || !pedirTexto("Número máximo de matrículas de honor: ", textoLimite)) {
                    return;
                }

                int limite;
                if (!convertirNumero(textoLimite, limite) || limite <= 0) {
                    std::cout << "Introduce un número entero mayor que cero.\n";
                    break;
                }

                if (!sistema.otorgarMatriculasHonor(curso, codigo, limite)) {
                    std::cout << "Ese curso no existe.\n";
                }
                break;
            }
            default:
                std::cout << "Esa opción no está en el menú.\n";
        }
    }
}
