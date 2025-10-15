#ifndef POV_HPP
#define POV_HPP

#include <random>

#include "color.hpp"
#include "config.hpp"
#include "vector.hpp"

namespace render {

  class pov {
    vector posicion;  // Punto P que representa el punto de vista
    vector destino;   // Punto D que representa el punto de destino de la visión
    vector norte;     // Vector n que representa el vector norte de la visión
    double angulo;    // Ángulo del campo de visión (GRADOS). Requiere ser cambiado a radianes

    vector v_focal;                         // Vector focal
    double d_focal;                         // Distancia focal
    std::array<double, 2> tamanio_ventana;  // Tamaño de la ventana en unidades (w x h)
    std::array<vector, 2> v_directores;     // Vectores directores

    inline double altura_px(double tamanio_ventana, int ratio_x,
                            int ratio_y);  // Altura de la imagen usando el ratio
    inline vector vector_focal(vector posicion, vector destino);  // Calculo del vector focal
    inline double distancia_focal(vector focal);                  // Magnitud del vector focal
    inline double altura_ventana(double vision,
                                 double distancia);  // Altura de la ventana de proyección
    inline double anchura_ventana();                 // Anchura de la ventana de proyección
    inline vector director_vf();                     // Vector unitario del vector focal
    inline vector director_u();                      // Vector unitario horizontal de la ventana
    inline vector director_v();                      // Vector unitario vertical de la ventana
    inline vector vector_h();                        // Función que devuelve el vector horizontal
    inline vector vector_v();                        // Función que devuelve el vector vertical
    inline vector
    desplazamiento_x();  // Función que devuelve el vector de desplazamiento horizontal
    inline vector desplazamiento_y();  // Función que devuelve el vector de desplazamiento vertical

    inline std::array<double, 2> origen_ventana();

  public:
    pov(parse::config cfg);             // Constructor de la clase del punto de vista
    std::array<int, 2> tamanio_imagen;  // Tamaño de la ventana en pixeles (w x h)

    std::mt19937_64 semilla;  // Semilla usada para generar números aleatorios
    vector origen;            // Punto de la esquina superior izquierda
  };

}  // namespace render

#endif
