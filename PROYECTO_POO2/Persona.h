#ifndef PERSONA_H
#define PERSONA_H

#include <string>
#include <iostream>

/**
 * @brief Clase abstracta pura que representa a cualquier entidad humana del sistema SmartLib.
 *
 * Define la interfaz comun para todos los tipos de usuarios, aplicando polimorfismo
 * dinamico mediante metodos virtuales puros. Encapsula los atributos de identidad
 * y el estado de prestamos de forma rigurosa.
 */
class Persona {
protected:
    std::string uid;
    std::string nombre;
    int librosPrestadosActuales;
    int maxLibrosPermitidos;

public:
    /**
     * @brief Constructor parametrizado de la clase abstracta Persona.
     * @param _uid       Identificador unico del usuario.
     * @param _nombre    Nombre completo del usuario.
     * @param _maxLibros Numero maximo de prestamos simultaneos permitidos.
     */
    Persona(std::string _uid, std::string _nombre, int _maxLibros)
        : uid(_uid), nombre(_nombre),
          librosPrestadosActuales(0), maxLibrosPermitidos(_maxLibros) {}

    /** @brief Destructor virtual obligatorio para evitar memory leaks en jerarquias polimorficas. */
    virtual ~Persona() {}

    // =========================================================
    // Getters encapsulados
    // =========================================================
    std::string getUid()    const { return uid; }
    std::string getNombre() const { return nombre; }
    int getLibrosPrestados()  const { return librosPrestadosActuales; }
    int getMaxLibros()        const { return maxLibrosPermitidos; }

    /**
     * @brief Intenta registrar un nuevo prestamo si el usuario no ha alcanzado su cuota.
     * @return true si el prestamo fue registrado exitosamente, false si se supero el limite.
     */
    bool registrarNuevoPrestamo() {
        if (librosPrestadosActuales < maxLibrosPermitidos) {
            librosPrestadosActuales++;
            return true;
        }
        return false;
    }

    /**
     * @brief Registra la devolucion de un material, decrementando el contador de prestamos activos.
     */
    void registrarDevolucion() {
        if (librosPrestadosActuales > 0) librosPrestadosActuales--;
    }

    // =========================================================
    // Metodos virtuales puros - Interfaz polimorfica obligatoria
    // =========================================================

    /**
     * @brief Muestra el perfil completo del usuario en consola. Implementacion obligatoria.
     */
    virtual void mostrarPerfil() const = 0;

    /**
     * @brief Calcula la tarifa de mora segun el tipo de usuario y los dias de retraso.
     * @param diasRetraso Numero de dias transcurridos despues de la fecha de devolucion pactada.
     * @return Monto total de la penalidad en dolares.
     */
    virtual double calcularTarifaMora(int diasRetraso) const = 0;
};

#endif // PERSONA_H
