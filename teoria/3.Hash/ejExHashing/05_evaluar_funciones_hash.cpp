/*
Ejercicio 5. Evaluación de funciones hash para cubetas
Fuente. 3.ejercicios-hashing.pdf, páginas 46–47.

Clasifica las seis propuestas en función del rango de índices, su
repetibilidad y la cobertura de cubetas. Las claves son enteros no
negativos. En la primera terna la tabla tiene M cubetas (M > 1).
En la segunda, A se analiza sobre una tabla de M*N cubetas y B y C sobre
M, con M primo impar y N primo. Distingue cobertura de distribución.
La clasificación se refiere a las fórmulas del PDF para tablas de datos.
*/

#include <array>
#include <cstddef>
#include <iostream>

enum class Funcion {
    Cociente, Constante, Aleatoria, ModuloProducto, Cuadrado, RestoInvertido
};

enum class Diagnostico {
    FueraDeRango, NoDeterminista, CoberturaParcial, CoberturaCompleta
};

Diagnostico evaluar(Funcion funcion, int M, int N);

int main() {
    const std::array<Funcion, 6> funciones{{
        Funcion::Cociente, Funcion::Constante, Funcion::Aleatoria,
        Funcion::ModuloProducto, Funcion::Cuadrado, Funcion::RestoInvertido
    }};
    const std::array<Diagnostico, 6> esperados{{
        Diagnostico::FueraDeRango, Diagnostico::CoberturaParcial,
        Diagnostico::NoDeterminista, Diagnostico::CoberturaCompleta,
        Diagnostico::CoberturaParcial, Diagnostico::CoberturaCompleta
    }};
    const std::array<const char*, 6> nombres{{
        "K/M", "1", "(K+random(M)) mod M", "K mod (M*N)", "K^2 mod M", "M-1-(K mod M)"
    }};
    const std::array<const char*, 4> mensajes{{
        "fuera de rango", "no determinista", "cobertura parcial", "cobertura completa"
    }};

    // Salida esperada
    // K/M: fuera de rango
    // 1: cobertura parcial
    // (K+random(M)) mod M: no determinista
    // K mod (M*N): cobertura completa
    // K^2 mod M: cobertura parcial
    // M-1-(K mod M): cobertura completa
    bool correcto = true;
    for (std::size_t i = 0; i < funciones.size(); ++i) {
        const Diagnostico resultado = evaluar(funciones[i], 7, 3);
        const auto codigo = static_cast<std::size_t>(resultado);
        const char* mensaje = codigo < mensajes.size() ? mensajes[codigo] : "diagnóstico desconocido";
        std::cout << nombres[i] << ": " << mensaje << '\n';
        correcto = correcto && resultado == esperados[i];
    }
    return correcto ? 0 : 1;
}
