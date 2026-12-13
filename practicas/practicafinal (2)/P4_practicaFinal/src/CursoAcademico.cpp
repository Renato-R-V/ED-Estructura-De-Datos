#include "CursoAcademico.h"

#include <iostream>
#include <queue>
#include <vector>

const double NOTA_PENDIENTE = -1.0;

CursoAcademico::CursoAcademico(const std::string& anio)
    : anio(anio) {}

std::string CursoAcademico::getAnio() const {
    return anio;
}

bool CursoAcademico::inscribir(const Estudiante& est, const Asignatura& asig) {
    return actas[est].emplace(asig, NOTA_PENDIENTE).second;
}

bool CursoAcademico::esNotaValida(double nota) {
    return nota >= 0.0 && nota <= 10.0;
}

bool CursoAcademico::calificar(const Estudiante& est, const Asignatura& asig, double nota) {
    const auto it_estudiante = actas.find(est);
    if (it_estudiante == actas.end() || !esNotaValida(nota)) {
        return false;
    }

    const auto it_nota = it_estudiante->second.find(asig);
    if (it_nota == it_estudiante->second.end()) {
        return false;
    }

    it_nota->second = nota;
    return true;
}

void CursoAcademico::otorgarMatriculasHonor(const Asignatura& asig, int limite) const {
    // si se conceden 0 o nº<0 de matriculas, no se continua
    if (limite <= 0) {
        return;
    }

    // --- nuestra clase local: Candidato --- 
    struct Candidato {
        const Estudiante* estudiante;
        double nota;
    };

    struct MenorPrioridad {
        bool operator()(const Candidato& a, const Candidato& b) const {
            if (a.nota != b.nota) {
                return a.nota < b.nota;
            }
            // en caso de empate, prioriza el ID menor.
            return *b.estudiante < *a.estudiante;
        }
    };
    // --- --- 

    // En top() queda la nota más alta y, en caso de empate, el ID menor.
    std::priority_queue<Candidato, std::vector<Candidato>, MenorPrioridad> candidatos;

    for (const auto& expediente : actas) {
        const auto it_nota = expediente.second.find(asig);
        if (it_nota == expediente.second.end() || it_nota->second == NOTA_PENDIENTE) {
            continue;
        }

        candidatos.push({&expediente.first, it_nota->second});
    }

    for (int mostrados = 0; mostrados < limite && !candidatos.empty(); ++mostrados) {
        const auto& ganador = candidatos.top();
        std::cout << ganador.estudiante->getId() << " - " << ganador.estudiante->getNombre()
                  << " - " << ganador.nota << '\n';
        candidatos.pop();
    }
}
