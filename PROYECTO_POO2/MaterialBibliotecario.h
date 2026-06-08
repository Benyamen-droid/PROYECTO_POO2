#ifndef MATERIALBIBLIOTECARIO_H
#define MATERIALBIBLIOTECARIO_H

#include <string>
#include <iostream>

/**
 * @brief Enumeracion de los estados transaccionales posibles de un material bibliotecario.
 */
enum class EstadoMaterial {
    DISPONIBLE,
    PRESTADO,
    RESERVADO,
    EN_MANTENIMIENTO
};

/**
 * @brief Clase abstracta pura que representa cualquier material del inventario bibliotecario.
 *
 * Base de la jerarquia de materiales. Define la interfaz comun para
 * LibroFisico y LibroDigital, aplicando el principio de abstraccion pura.
 */
class MaterialBibliotecario {
protected:
    std::string identificador; ///< ISBN (libros fisicos) o UUID (digitales).
    std::string titulo;
    std::string autor;
    int         anio;
    EstadoMaterial estado;

public:
    /**
     * @brief Constructor base del material bibliotecario.
     */
    MaterialBibliotecario(std::string _id, std::string _titulo,
                          std::string _autor, int _anio)
        : identificador(_id), titulo(_titulo), autor(_autor),
          anio(_anio), estado(EstadoMaterial::DISPONIBLE) {}

    virtual ~MaterialBibliotecario() {}

    // Getters encapsulados
    std::string    getIdentificador() const { return identificador; }
    std::string    getTitulo()        const { return titulo; }
    std::string    getAutor()         const { return autor; }
    int            getAnio()          const { return anio; }
    EstadoMaterial getEstado()        const { return estado; }

    /** @brief Cambia el estado transaccional del material. */
    void setEstado(EstadoMaterial nuevoEstado) { estado = nuevoEstado; }

    /** @brief Retorna una representacion en texto del estado actual. */
    std::string getEstadoStr() const {
        switch (estado) {
            case EstadoMaterial::DISPONIBLE:       return "Disponible";
            case EstadoMaterial::PRESTADO:         return "Prestado";
            case EstadoMaterial::RESERVADO:        return "Reservado";
            case EstadoMaterial::EN_MANTENIMIENTO: return "En Mantenimiento";
            default:                               return "Desconocido";
        }
    }

    /** @brief Muestra la informacion completa del material. Implementacion obligatoria. */
    virtual void mostrarInfo() const = 0;
};

#endif // MATERIALBIBLIOTECARIO_H
