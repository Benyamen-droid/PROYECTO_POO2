#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>
#include <string>
#include "Persona.h"
#include "MaterialBibliotecario.h"
#include "Prestamo.h"

/**
 * @brief Clase contenedora principal del ecosistema SmartLib v2.0.
 *
 * Compone y administra las colecciones de usuarios, materiales y prestamos
 * usando punteros inteligentes (std::shared_ptr) para garantizar la liberacion
 * automatica de memoria (RAII). Actua como orquestador central de todas las
 * operaciones bibliotecarias.
 *
 * Relaciones UML implementadas:
 *   - Composicion (1 a 0..*) con MaterialBibliotecario
 *   - Composicion (1 a 0..*) con Persona
 *   - Agregacion  (1 a *)    con Prestamo
 */
class Biblioteca {
private:
    std::string nombreInstitucion;

    /// Coleccion de usuarios (Composicion): ciclo de vida controlado por Biblioteca.
    std::vector<std::shared_ptr<Persona>> listaUsuarios;

    /// Coleccion de materiales (Composicion).
    std::vector<std::shared_ptr<MaterialBibliotecario>> catalogo;

    /// Coleccion de prestamos (Agregacion): los prestamos referencian a usuarios y materiales.
    std::vector<std::shared_ptr<Prestamo>> historialPrestamos;

    int contadorPrestamos; ///< Contador interno para generar IDs unicos de prestamo.

public:
    /**
     * @brief Constructor de Biblioteca.
     * @param _nombre Nombre de la institucion o sucursal.
     */
    explicit Biblioteca(std::string _nombre)
        : nombreInstitucion(_nombre), contadorPrestamos(0) {}

    // =========================================================
    // Gestion de Usuarios
    // =========================================================

    /**
     * @brief Registra un nuevo usuario en el sistema.
     * @param usuario Puntero compartido al usuario (Estudiante o Profesor).
     */
    void registrarUsuario(std::shared_ptr<Persona> usuario) {
        listaUsuarios.push_back(usuario);
        std::cout << "-> Usuario '" << usuario->getNombre()
                  << "' registrado con exito en C++." << std::endl;
    }

    /**
     * @brief Despliega el reporte completo de usuarios usando polimorfismo dinamico.
     * Itera sobre la coleccion base e invoca mostrarPerfil() en tiempo de ejecucion.
     */
    void desplegarUsuarios() const {
        std::cout << "\n=== REPORTE DE USUARIOS - " << nombreInstitucion << " ===" << std::endl;
        for (const auto& usr : listaUsuarios) {
            usr->mostrarPerfil(); // Polimorfismo dinamico via vtable
        }
    }

    /**
     * @brief Busca un usuario por su UID unico.
     * @param _uid UID a buscar.
     * @return shared_ptr al usuario encontrado, o nullptr si no existe.
     */
    std::shared_ptr<Persona> buscarUsuarioPorUid(const std::string& _uid) {
        auto it = std::find_if(listaUsuarios.begin(), listaUsuarios.end(),
            [&_uid](const std::shared_ptr<Persona>& usr) {
                return usr->getUid() == _uid;
            });
        return (it != listaUsuarios.end()) ? *it : nullptr;
    }

    // =========================================================
    // Gestion del Catalogo de Materiales
    // =========================================================

    /**
     * @brief Agrega un material al catalogo de la biblioteca.
     * @param material Puntero compartido al material (LibroFisico o LibroDigital).
     */
    void registrarMaterial(std::shared_ptr<MaterialBibliotecario> material) {
        catalogo.push_back(material);
        std::cout << "-> Material '" << material->getTitulo()
                  << "' indexado en el catalogo." << std::endl;
    }

    /**
     * @brief Despliega el catalogo completo usando polimorfismo dinamico.
     */
    void desplegarCatalogo() const {
        std::cout << "\n=== CATALOGO DE MATERIALES - " << nombreInstitucion << " ===" << std::endl;
        for (const auto& mat : catalogo) {
            mat->mostrarInfo(); // Polimorfismo dinamico
        }
    }

    /**
     * @brief Busca materiales por titulo o autor (busqueda parcial, insensible a mayusculas).
     * @param criterio Termino de busqueda.
     */
    void buscarMaterial(const std::string& criterio) const {
        std::cout << "\n=== BUSQUEDA: \"" << criterio << "\" ===" << std::endl;
        bool encontrado = false;
        for (const auto& mat : catalogo) {
            if (mat->getTitulo().find(criterio) != std::string::npos ||
                mat->getAutor().find(criterio)  != std::string::npos) {
                mat->mostrarInfo();
                encontrado = true;
            }
        }
        if (!encontrado)
            std::cout << "  No se encontraron materiales con ese criterio." << std::endl;
    }

    /**
     * @brief Busca un material por su identificador (ISBN/UUID).
     */
    std::shared_ptr<MaterialBibliotecario> buscarMaterialPorId(const std::string& id) {
        auto it = std::find_if(catalogo.begin(), catalogo.end(),
            [&id](const std::shared_ptr<MaterialBibliotecario>& m) {
                return m->getIdentificador() == id;
            });
        return (it != catalogo.end()) ? *it : nullptr;
    }

    // =========================================================
    // Gestion de Prestamos
    // =========================================================

    /**
     * @brief Realiza un prestamo vinculando usuario y material, validando disponibilidad y cuota.
     * @param uidUsuario ID del usuario solicitante.
     * @param idMaterial ISBN/UUID del material.
     * @param fechaSalida    Fecha de inicio del prestamo.
     * @param fechaDevolucion Fecha limite de devolucion.
     */
    void realizarPrestamo(const std::string& uidUsuario,
                          const std::string& idMaterial,
                          const std::string& fechaSalida,
                          const std::string& fechaDevolucion) {
        auto usuario  = buscarUsuarioPorUid(uidUsuario);
        auto material = buscarMaterialPorId(idMaterial);

        if (!usuario) {
            std::cout << "  [ERROR] Usuario con UID '" << uidUsuario << "' no encontrado." << std::endl;
            return;
        }
        if (!material) {
            std::cout << "  [ERROR] Material con ID '" << idMaterial << "' no encontrado." << std::endl;
            return;
        }
        if (material->getEstado() != EstadoMaterial::DISPONIBLE) {
            std::cout << "  [RESTRICCION] El material '"
                      << material->getTitulo() << "' no esta disponible." << std::endl;
            return;
        }
        if (!usuario->registrarNuevoPrestamo()) {
            std::cout << "  [RESTRICCION] El usuario '" << usuario->getNombre()
                      << "' ha alcanzado su limite de prestamos simultaneos ("
                      << usuario->getMaxLibros() << ")." << std::endl;
            return;
        }

        material->setEstado(EstadoMaterial::PRESTADO);
        std::string idPrestamo = "PRE-" + std::to_string(++contadorPrestamos);
        auto prestamo = std::make_shared<Prestamo>(
            idPrestamo, usuario, material, fechaSalida, fechaDevolucion);
        historialPrestamos.push_back(prestamo);

        std::cout << "\n  [PRESTAMO APROBADO] ID: " << idPrestamo
                  << " | " << usuario->getNombre()
                  << " <=> " << material->getTitulo()
                  << " | Vence: " << fechaDevolucion << std::endl;
    }

    /**
     * @brief Procesa la devolucion de un prestamo dado su ID.
     * @param idPrestamo   ID del prestamo a cerrar.
     * @param diasRetraso  Dias de mora (0 si fue puntual).
     */
    void procesarDevolucion(const std::string& idPrestamo, int diasRetraso = 0) {
        for (auto& p : historialPrestamos) {
            if (p->getIdPrestamo() == idPrestamo) {
                p->procesarDevolucion(diasRetraso);
                return;
            }
        }
        std::cout << "  [ERROR] Prestamo '" << idPrestamo << "' no encontrado." << std::endl;
    }

    /**
     * @brief Genera el reporte de auditoria de todos los prestamos registrados.
     */
    void reporteAuditoria() const {
        std::cout << "\n=== REPORTE DE AUDITORIA DE PRESTAMOS ===" << std::endl;
        for (const auto& p : historialPrestamos) {
            p->mostrarResumen();
        }
    }
};

#endif // BIBLIOTECA_H
