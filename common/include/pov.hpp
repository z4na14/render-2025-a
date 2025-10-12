#ifndef VECTOR_HPP
#define VECTOR_HPP

#include "config.hpp"
#include "scenario.hpp"
#include "vector.hpp"

namespace render {

  class pov {
    vector vista;    // Punto P que representa el punto de vista
    vector destino;  // Punto D que representa el punto de destino de la visión
    vector norte;    // Vector n que representa el vector norte de la visión
    double angulo;   // Ángulo del campo de visión (GRADOS). Requiere ser cambiado a radianes

    int image_size(int aspect_width, int aspect_length,
                   int image_width);  // Función que calcula el tamaño de la imagen a generar
    vector vector_focal(vector P, vector D);  // Funcion que devuelve el vector focal
    double distancia_focal(vector v);         // Funcion que devuelve la distancia focal
    double altura_proyeccion(
        double distancia, double campo_vision);  // Función que devuelve la altura de la proyección
    double anchura_ventana(double altura, int aspect_length,
                           int aspect_width);  // Funcion que devuelve la anchura de la ventana
    vector director_vf(vector v);              // Función que devuelve el vector director vf
    vector director_u(vector n, vector v);     // Función que devuelve el vector director u
    vector director_v(vector v);               // Funcion que devuelve el vector director v
    vector vector_h(double anchura_p,
                    vector director_u);  // Función que devuelve el vector horizontal
    vector vector_v(double altura_p, vector director_v);  // Función que devuelve el vector vertical
    vector desplazamiento_x(
        vector ph, double ancho);  // Función que devuelve el vector de desplazamiento horizontal
    vector desplazamiento_y(
        vector pv, double alto);  // Función que devuelve el vector de desplazamiento vertical
    vector origen(vector ph, vector pv, vector director_vf, vector p, vector d_x,
                  vector d_y);  // Función que devuelve el origen de la ventana de proyección

  public:
    pov(parse::config config,
        parse::scene_context scn);  // Constructor de la clase del punto de vista
  };

}  // namespace render

#endif
