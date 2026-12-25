/*
Ejercicio 4. Base de datos multiclave
Fuente. 3.ejercicios-hashing.pdf, página 45.

Indexa empleados por nombre, DNI y NIP. Los tres índices hash deben apuntar
al mismo registro para evitar duplicar su información. Para probar el
esquema se representa el registro físico en memoria y se usan datos
ficticios, con valores únicos en los tres índices. Cada consulta devuelve
un puntero al registro o nullptr si la clave no existe.
*/

#include <iostream>
#include <list>
#include <string>
#include <unordered_map>

struct Empleado {
    std::string nombre;
    std::string dni;
    std::string nip;
};

class RegistroEmpleados {
    std::list<Empleado> datos;
    std::unordered_map<std::string, const Empleado*> indice_nombre;
    std::unordered_map<std::string, const Empleado*> indice_dni;
    std::unordered_map<std::string, const Empleado*> indice_nip;

public:
    void agregar(const Empleado& empleado);
    const Empleado* buscar_nombre(const std::string& nombre) const;
    const Empleado* buscar_dni(const std::string& dni) const;
    const Empleado* buscar_nip(const std::string& nip) const;
};

int main() {
    RegistroEmpleados registro;
    registro.agregar({"Ana", "DNI-1", "NIP-1"});
    registro.agregar({"Luis", "DNI-2", "NIP-2"});

    const Empleado* ana = registro.buscar_nombre("Ana");
    const bool mismo_registro = ana && ana->nombre == "Ana" &&
        registro.buscar_dni("DNI-1") == ana && registro.buscar_nip("NIP-1") == ana;
    const Empleado* luis = registro.buscar_nip("NIP-2");
    const bool segundo_registro = luis && luis->nombre == "Luis" && luis != ana;
    const bool ausente = registro.buscar_dni("DNI-3") == nullptr;

    // Salida esperada
    // Mismo registro por tres claves: true
    // Segundo registro: true
    // DNI ausente: true
    std::cout << std::boolalpha << "Mismo registro por tres claves: " << mismo_registro << '\n'
              << "Segundo registro: " << segundo_registro << '\n'
              << "DNI ausente: " << ausente << '\n';
    return mismo_registro && segundo_registro && ausente ? 0 : 1;
}
