#ifndef VECTOR_HPP
#define VECTOR_HPP

#include "config.hpp"
#include "vector.hpp"
#include "color.hpp"

namespace render {

  class pov {
    vector vista;    // Punto P que representa el punto de vista
    vector destino;  // Punto D que representa el punto de destino de la visión
    vector norte;    // Vector n que representa el vector norte de la visión
    double angulo;   // Ángulo del campo de visión (GRADOS). Requiere ser cambiado a radianes

    int image_size();            // Función que calcula el tamaño de la imagen a generar
    vector vector_focal();       // Funcion que devuelve el vector focal
    double distancia_focal();    // Funcion que devuelve la distancia focal
    double altura_proyeccion();  // Función que devuelve la altura de la proyección
    double anchura_ventana();    // Funcion que devuelve la anchura de la ventana
    vector director_vf();        // Función que devuelve el vector director vf
    vector director_u();         // Función que devuelve el vector director u
    vector director_v();         // Funcion que devuelve el vector director v
    vector vector_h();           // Función que devuelve el vector horizontal
    vector vector_v();           // Función que devuelve el vector vertical
    vector desplazamiento_x();   // Función que devuelve el vector de desplazamiento horizontal
    vector desplazamiento_y();   // Función que devuelve el vector de desplazamiento vertical

  public:
    pov(parse::config cfg);       // Constructor de la clase del punto de vista
    vector origen_punto_vista();  // Función que devuelve el origen de la ventana de proyección

}  // namespace render

#endif
