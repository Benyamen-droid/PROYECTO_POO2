#ifndef PRESTAMO_H
#define PRESTAMO_H

#include <string>
#include <iostream>
#include <memory>
#include "Persona.h"
#include "MaterialBibliotecario.h"

/**
 * @brief Entidad de asociacion que vincula un usuario con un material bibliotecario.
 *
 * Registra la transaccion completa de prestamo: usuario, material, fechas
 * y calculo automatico de penalidad por mora.
 */
class Prestamo {
private:
    std::string                          idPrestamo;      ///< Identificador unico del prestamo.
    std::shared_ptr<Persona>             usuario;         ///< Referencia al usuario que realiza el prestamo.
    std::shared_ptr<MaterialBibliotecario> material;      ///< Referencia al material prestado.
    std::string                          fechaSalida;     ///< Fecha de inicio del prestamo (YYYY-MM-DD).
    std::string                          fechaDevolucionPactada; ///< Fecha limite de devolucion.
    bool                                 devuelto;        ///< Indica si el material ya fue devuelto.

public:
    /**
     * @brief Constructor de Prestamo.
     * @param _id        ID unico del prestamo.
     * @param _usuario   Puntero compartido al usuario.
     * @param _material  Puntero compartido al material.
     * @param _salida    Fecha de salida del material.
     * @param _devolucion Fecha pactada de devolucion.
     */
    Prestamo(std::string _id,
             std::shared_ptr<Persona> _usuario,
             std::shared_ptr<MaterialBibliotecario> _material,
             std::string _salida,
             std::string _devolucion)
        : idPrestamo(_id), usuario(_usuario), material(_material),
          fechaSalida(_salida), fechaDevolucionPactada(_devolucion), devuelto(false) {}

    // Getters
    std::string                          getIdPrestamo()           const { return idPrestamo; }
    std::shared_ptr<Persona>             getUsuario()              const { return usuario; }
    std::shared_ptr<MaterialBibliotecario> getMaterial()           const { return material; }
    std::string                          getFechaSalida()          const { return fechaSalida; }
    std::string                          getFechaDevolucionPactada() const { return fechaDevolucionPactada; }
    bool                                 isDevuelto()              const { return devuelto; }

    /**
     * @brief Procesa la devolucion del material, calculando penalidad si hay mora.
     * @param diasRetraso Dias de retraso en la devolucion (0 si fue a tiempo).
     */
    void procesarDevolucion(int diasRetraso = 0) {
        if (devuelto) {
            std::cout << "  [AVISO] El prestamo " << idPrestamo << " ya fue cerrado." << std::endl;
            return;
        }
        devuelto = true;
        material->setEstado(EstadoMaterial::DISPONIBLE);
        usuario->registrarDevolucion();

        double multa = usuario->calcularTarifaMora(diasRetraso);
        std::cout << "\n--- DEVOLUCION PROCESADA ---" << std::endl;
        std::cout << "  Prestamo ID : " << idPrestamo << std::endl;
        std::cout << "  Usuario     : " << usuario->getNombre() << std::endl;
        std::cout << "  Material    : " << material->getTitulo() << std::endl;
        std::cout << "  Dias retraso: " << diasRetraso << std::endl;
        if (multa > 0.0) {
            std::cout << "  ** PENALIDAD APLICADA: $" << multa << " **" << std::endl;
        } else {
            std::cout << "  Sin penalidad (devolucion a tiempo)." << std::endl;
        }
    }

    /** @brief Muestra el resumen del prestamo en consola. */
    void mostrarResumen() const {
        std::cout << "  Prestamo [" << idPrestamo << "] "
                  << "Usuario: "   << usuario->getNombre()
                  << " | Material: " << material->getTitulo()
                  << " | Salida: "   << fechaSalida
                  << " | Vence: "    << fechaDevolucionPactada
                  << " | Estado: "   << (devuelto ? "CERRADO" : "ACTIVO")
                  << std::endl;
    }
};

#endif // PRESTAMO_H
