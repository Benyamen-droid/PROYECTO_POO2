#ifndef ESTUDIANTE_H
#define ESTUDIANTE_H

#include "Persona.h"

/**
 * @brief Subclase concreta que representa a un Estudiante universitario.
 *
 * Implementa las politicas restrictivas estandar:
 *   - Maximo 3 prestamos simultaneos.
 *   - Tarifa de mora: $1.50 por dia de retraso.
 *   - Periodo maximo de prestamo: 7 dias.
 */
class Estudiante : public Persona {
private:
    std::string codigoEstudiante; ///< Codigo unico de matricula del estudiante.
    std::string carrera;          ///< Nombre de la carrera o programa academico.

public:
    /**
     * @brief Constructor de Estudiante.
     * @param _uid     Identificador unico del sistema.
     * @param _nombre  Nombre completo.
     * @param _codigo  Codigo de matricula universitaria.
     * @param _carrera Carrera o programa que cursa.
     */
    Estudiante(std::string _uid, std::string _nombre,
               std::string _codigo, std::string _carrera)
        : Persona(_uid, _nombre, 3),
          codigoEstudiante(_codigo), carrera(_carrera) {}

    // Getters adicionales especificos de Estudiante
    std::string getCodigoEstudiante() const { return codigoEstudiante; }
    std::string getCarrera()          const { return carrera; }

    /**
     * @brief Implementacion concreta del perfil de estudiante.
     */
    void mostrarPerfil() const override {
        std::cout << "[ESTUDIANTE] UID: " << uid
                  << " | Nombre: "       << nombre
                  << " | Codigo: "       << codigoEstudiante
                  << " | Carrera: "      << carrera
                  << " | Prestamos Activos: "
                  << librosPrestadosActuales << "/" << maxLibrosPermitidos
                  << std::endl;
    }

    /**
     * @brief Los estudiantes pagan $1.50 por cada dia de retraso en la devolucion.
     * @param diasRetraso Dias de mora acumulados.
     * @return Multa total en dolares (0.0 si no hay mora).
     */
    double calcularTarifaMora(int diasRetraso) const override {
        return (diasRetraso > 0) ? static_cast<double>(diasRetraso) * 1.50 : 0.0;
    }
};

#endif // ESTUDIANTE_H
