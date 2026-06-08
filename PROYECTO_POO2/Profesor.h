#ifndef PROFESOR_H
#define PROFESOR_H

#include "Persona.h"

/**
 * @brief Subclase concreta que representa a un Profesor o Investigador universitario.
 *
 * Implementa privilegios ampliados de investigacion:
 *   - Maximo 10 prestamos simultaneos.
 *   - Tarifa de mora diferenciada: $0.50 por dia de retraso.
 *   - Periodo maximo de prestamo: 30 dias.
 */
class Profesor : public Persona {
private:
    std::string departamento; ///< Departamento academico al que pertenece el profesor.

public:
    /**
     * @brief Constructor de Profesor.
     * @param _uid          Identificador unico del sistema.
     * @param _nombre       Nombre completo.
     * @param _departamento Departamento academico o area de investigacion.
     */
    Profesor(std::string _uid, std::string _nombre, std::string _departamento)
        : Persona(_uid, _nombre, 10), departamento(_departamento) {}

    // Getter especifico de Profesor
    std::string getDepartamento() const { return departamento; }

    /**
     * @brief Implementacion concreta del perfil de profesor.
     */
    void mostrarPerfil() const override {
        std::cout << "[PROFESOR] UID: "     << uid
                  << " | Nombre: "          << nombre
                  << " | Departamento: "    << departamento
                  << " | Prestamos Activos: "
                  << librosPrestadosActuales << "/" << maxLibrosPermitidos
                  << std::endl;
    }

    /**
     * @brief Los profesores tienen tarifa de penalizacion diferenciada: $0.50 por dia.
     * @param diasRetraso Dias de mora acumulados.
     * @return Multa total en dolares (0.0 si no hay mora).
     */
    double calcularTarifaMora(int diasRetraso) const override {
        return (diasRetraso > 0) ? static_cast<double>(diasRetraso) * 0.50 : 0.0;
    }
};

#endif // PROFESOR_H
