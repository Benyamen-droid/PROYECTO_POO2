/**
 * @file main.cpp
 * @brief Punto de entrada del sistema SmartLib v2.0 (implementacion C++17).
 *
 * Demuestra el flujo completo de transacciones:
 *   1. Registro de usuarios (Estudiante y Profesor) con polimorfismo.
 *   2. Registro de materiales (LibroFisico y LibroDigital) con polimorfismo.
 *   3. Realizacion de prestamos con validacion de cuota y disponibilidad.
 *   4. Procesamiento de devoluciones con calculo automatico de penalidades.
 *   5. Reportes de auditoria en consola.
 *   6. Iteracion polimorfica sobre colecciones base (demostracion de vtable).
 *
 * Compilacion:
 *   g++ -std=c++17 -Wall -Wextra main.cpp -o smartlib
 *
 * @author SmartLib Development Team
 * @version 2.0
 */

#include <iostream>
#include <memory>
#include <vector>
#include <iomanip>

#include "Biblioteca.h"
#include "Estudiante.h"
#include "Profesor.h"
#include "LibroFisico.h"
#include "LibroDigital.h"

// ─────────────────────────────────────────────────────────────
// Funcion auxiliar: cabecera de seccion para la consola
// ─────────────────────────────────────────────────────────────
void seccion(const std::string& titulo) {
    std::cout << "\n";
    std::cout << "============================================================\n";
    std::cout << "  " << titulo << "\n";
    std::cout << "============================================================" << std::endl;
}

int main() {
    std::cout << std::fixed << std::setprecision(2);

    // ─────────────────────────────────────────────────────────
    // 1. INICIALIZACION DE LA BIBLIOTECA
    // ─────────────────────────────────────────────────────────
    seccion("SMARTLIB v2.0 - Sistema de Gestion Bibliotecaria");
    Biblioteca smartLib("Biblioteca Central de Ingenieria - UNAP");

    // ─────────────────────────────────────────────────────────
    // 2. REGISTRO DE USUARIOS - Polimorfismo: base Persona
    // ─────────────────────────────────────────────────────────
    seccion("FASE 1: Registro de Usuarios");

    // Instanciacion con punteros inteligentes (RAII)
    auto estudiante1 = std::make_shared<Estudiante>(
        "E001", "Carlos Mendoza", "20241045", "Ingenieria de Sistemas");

    auto estudiante2 = std::make_shared<Estudiante>(
        "E002", "Lucia Flores", "20241102", "Ingenieria Civil");

    auto profesor1   = std::make_shared<Profesor>(
        "P001", "Dr. Arthur Dynamic", "Ciencias de la Computacion");

    auto profesor2   = std::make_shared<Profesor>(
        "P002", "Mg. Aldo Zanabria", "Informatica y Sistemas");

    smartLib.registrarUsuario(estudiante1);
    smartLib.registrarUsuario(estudiante2);
    smartLib.registrarUsuario(profesor1);
    smartLib.registrarUsuario(profesor2);

    // Despliegue polimorfismo: iteracion sobre std::vector<shared_ptr<Persona>>
    smartLib.desplegarUsuarios();

    // ─────────────────────────────────────────────────────────
    // 3. REGISTRO DE MATERIALES - Polimorfismo: base MaterialBibliotecario
    // ─────────────────────────────────────────────────────────
    seccion("FASE 2: Carga del Catalogo de Materiales");

    auto libro1 = std::make_shared<LibroFisico>(
        "978-0-13-235088-4", "The Pragmatic Programmer",
        "Hunt & Thomas", 2019, "A3", "Estante-07");

    auto libro2 = std::make_shared<LibroFisico>(
        "978-0-13-468599-1", "Clean Code",
        "Robert C. Martin", 2008, "B1", "Estante-02");

    auto libro3 = std::make_shared<LibroFisico>(
        "978-0-201-63361-0", "Design Patterns",
        "Gamma, Helm, Johnson, Vlissides", 1994, "C2", "Estante-11");

    auto digital1 = std::make_shared<LibroDigital>(
        "UUID-7F3A-9D21", "Python Object-Oriented Programming",
        "Dusty Phillips", 2018,
        "https://smartlib.unap.edu.pe/digital/python-oop-phillips.pdf", 12.4);

    auto digital2 = std::make_shared<LibroDigital>(
        "UUID-4B1C-2E78", "C++ Primer 6th Edition",
        "Lippman, Lajoie & Moo", 2023,
        "https://smartlib.unap.edu.pe/digital/cpp-primer-6ed.pdf", 45.7);

    smartLib.registrarMaterial(libro1);
    smartLib.registrarMaterial(libro2);
    smartLib.registrarMaterial(libro3);
    smartLib.registrarMaterial(digital1);
    smartLib.registrarMaterial(digital2);

    smartLib.desplegarCatalogo();

    // ─────────────────────────────────────────────────────────
    // 4. MOTOR DE CONSULTAS
    // ─────────────────────────────────────────────────────────
    seccion("FASE 3: Motor de Consultas Avanzadas");
    smartLib.buscarMaterial("Clean");
    smartLib.buscarMaterial("Martin");

    // ─────────────────────────────────────────────────────────
    // 5. TRANSACCIONES DE PRESTAMO
    // ─────────────────────────────────────────────────────────
    seccion("FASE 4: Registro de Prestamos");

    smartLib.realizarPrestamo("E001", "978-0-13-235088-4",
                               "2026-06-01", "2026-06-08");  // Limite: 7 dias (estudiante)

    smartLib.realizarPrestamo("E001", "978-0-13-468599-1",
                               "2026-06-01", "2026-06-08");

    smartLib.realizarPrestamo("P001", "978-0-201-63361-0",
                               "2026-06-01", "2026-07-01");  // Limite: 30 dias (profesor)

    smartLib.realizarPrestamo("P002", "UUID-7F3A-9D21",
                               "2026-06-01", "2026-07-01");

    // Intento de prestamo de material no disponible (ya prestado)
    std::cout << "\n[Escenario de restriccion]: Intento de prestamo de material ocupado:" << std::endl;
    smartLib.realizarPrestamo("E002", "978-0-13-235088-4",
                               "2026-06-02", "2026-06-09");

    // ─────────────────────────────────────────────────────────
    // 6. DEVOLUCIONES Y CALCULO DE PENALIDADES
    // ─────────────────────────────────────────────────────────
    seccion("FASE 5: Devoluciones y Penalidades por Mora");

    // Devolucion sin mora (puntual)
    smartLib.procesarDevolucion("PRE-3", 0);

    // Devolucion con mora (estudiante: 5 dias de retraso -> $7.50)
    smartLib.procesarDevolucion("PRE-1", 5);

    // Devolucion con mora (profesor: 10 dias de retraso -> $5.00)
    smartLib.procesarDevolucion("PRE-4", 10);

    // ─────────────────────────────────────────────────────────
    // 7. POLIMORFISMO EXPLICITO: iteracion sobre coleccion base
    // ─────────────────────────────────────────────────────────
    seccion("FASE 6: Demostracion de Polimorfismo Dinamico (vtable)");

    std::cout << "\nCalculo de mora para 7 dias de retraso sobre cada tipo de usuario:" << std::endl;
    std::vector<std::shared_ptr<Persona>> todosLosUsuarios = {
        estudiante1, estudiante2, profesor1, profesor2
    };
    for (const auto& usr : todosLosUsuarios) {
        usr->mostrarPerfil();
        std::cout << "  -> Mora calculada (7 dias): $"
                  << usr->calcularTarifaMora(7) << "\n" << std::endl;
    }

    // ─────────────────────────────────────────────────────────
    // 8. REPORTE FINAL DE AUDITORIA
    // ─────────────────────────────────────────────────────────
    seccion("FASE 7: Reporte Final de Auditoria");
    smartLib.reporteAuditoria();
    smartLib.desplegarCatalogo();

    seccion("SmartLib v2.0 - Ejecucion finalizada correctamente");
    return 0;
}
