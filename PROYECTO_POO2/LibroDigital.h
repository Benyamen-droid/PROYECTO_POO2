#ifndef LIBRODIGITAL_H
#define LIBRODIGITAL_H

#include "MaterialBibliotecario.h"

/**
 * @brief Subclase concreta que representa un libro o recurso digital del inventario.
 *
 * Extiende MaterialBibliotecario con atributos propios del formato digital:
 * URL de acceso y tamano del archivo en megabytes.
 */
class LibroDigital : public MaterialBibliotecario {
private:
    std::string url;      ///< Enlace de acceso al recurso digital.
    double      tamanoMB; ///< Tamano del archivo en megabytes.

public:
    /**
     * @brief Constructor de LibroDigital.
     * @param _uuid     Identificador UUID del recurso.
     * @param _titulo   Titulo del recurso.
     * @param _autor    Autor o autores.
     * @param _anio     Anio de publicacion.
     * @param _url      URL de acceso al recurso.
     * @param _tamanoMB Tamano del archivo en MB.
     */
    LibroDigital(std::string _uuid, std::string _titulo,
                 std::string _autor, int _anio,
                 std::string _url, double _tamanoMB)
        : MaterialBibliotecario(_uuid, _titulo, _autor, _anio),
          url(_url), tamanoMB(_tamanoMB) {}

    std::string getUrl()      const { return url; }
    double      getTamanoMB() const { return tamanoMB; }

    void mostrarInfo() const override {
        std::cout << "[DIGITAL] UUID: " << identificador
                  << " | Titulo: "      << titulo
                  << " | Autor: "       << autor
                  << " | Anio: "        << anio
                  << " | URL: "         << url
                  << " | Tamano: "      << tamanoMB << " MB"
                  << " | Estado: "      << getEstadoStr()
                  << std::endl;
    }
};

#endif // LIBRODIGITAL_H
