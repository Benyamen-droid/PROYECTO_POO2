#ifndef LIBROFISICO_H
#define LIBROFISICO_H

#include "MaterialBibliotecario.h"

/**
 * @brief Subclase concreta que representa un libro fisico del inventario.
 *
 * Extiende MaterialBibliotecario con atributos de ubicacion fisica:
 * pasillo y estante donde se encuentra almacenado.
 */
class LibroFisico : public MaterialBibliotecario {
private:
    std::string pasillo; ///< Pasillo de la biblioteca donde se ubica el libro.
    std::string estante; ///< Numero o referencia del estante especifico.

public:
    /**
     * @brief Constructor de LibroFisico.
     * @param _isbn    Numero ISBN del libro.
     * @param _titulo  Titulo del libro.
     * @param _autor   Autor o autores.
     * @param _anio    Anio de publicacion.
     * @param _pasillo Pasillo de ubicacion en la biblioteca.
     * @param _estante Identificador del estante.
     */
    LibroFisico(std::string _isbn, std::string _titulo,
                std::string _autor, int _anio,
                std::string _pasillo, std::string _estante)
        : MaterialBibliotecario(_isbn, _titulo, _autor, _anio),
          pasillo(_pasillo), estante(_estante) {}

    std::string getPasillo() const { return pasillo; }
    std::string getEstante() const { return estante; }

    void mostrarInfo() const override {
        std::cout << "[FISICO] ISBN: " << identificador
                  << " | Titulo: "    << titulo
                  << " | Autor: "     << autor
                  << " | Anio: "      << anio
                  << " | Ubicacion: Pasillo " << pasillo << " - Estante " << estante
                  << " | Estado: "    << getEstadoStr()
                  << std::endl;
    }
};

#endif // LIBROFISICO_H
