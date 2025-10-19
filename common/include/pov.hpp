#ifndef POV_HPP
#define POV_HPP

#include <random>

#include "config.hpp"
#include "scenario.hpp"
#include "vector.hpp"


namespace render {

  class pov {
    vector posicion;  // Punto P que representa el punto de vista
    vector destino;   // Punto D que representa el punto de destino de la visión
    vector norte;     // Vector n que representa el vector norte de la visión
    double angulo;    // Ángulo del campo de visión (GRADOS). Requiere ser cambiado a radianes

    std::array<double, 2> tamanio_ventana{
      anchura_ventana(), altura_ventana()};  // Tamaño de la ventana en unidades (w x h)

    [[nodiscard]] inline double altura_px() const;         // Altura de la imagen usando el ratio
    [[nodiscard]] inline vector vector_focal() const;      // Calculo del vector focal
    [[nodiscard]] inline double distancia_focal() const;   // Magnitud del vector focal
    [[nodiscard]] inline double altura_ventana() const;    // Altura de la ventana de proyección
    [[nodiscard]] inline double anchura_ventana() const;   // Anchura de la ventana de proyección
    [[nodiscard]] inline vector director_vf() const;       // Vector unitario del vector focal
    [[nodiscard]] inline vector director_u() const;        // Vector unitario horizontal de la ventana
    [[nodiscard]] inline vector director_v() const;        // Vector unitario vertical de la ventana
    [[nodiscard]] inline vector vector_h() const;          // Función que devuelve el vector horizontal
    [[nodiscard]] inline vector vector_v() const;          // Función que devuelve el vector vertical
    [[nodiscard]] inline vector desplazamiento_x() const;  // Función que devuelve el vector de desplazamiento horizontal
    [[nodiscard]] inline vector desplazamiento_y() const;  // Función que devuelve el vector de desplazamiento vertical

    void origen_ventana();  // Calcular y almacenar en la variable pública las coordenadas del punto
                            // de origen

  public:
    pov(parse::config const & cfg, parse::scene_context const & scene);             // Constructor de la clase del punto de vista
    std::array<int, 2> tamanio_imagen;  // Tamaño de la ventana en pixeles (w x h)

    std::mt19937_64 semilla;       // Semilla usada para generar números aleatorios
    vector origen{0.0, 0.0, 0.0};  // Punto de la esquina superior izquierda
  };

}  // namespace render

#endif
