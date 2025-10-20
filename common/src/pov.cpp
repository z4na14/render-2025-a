#include <array>
#include <cmath>
#include <numbers>

#include "pov.hpp"
#include "config.hpp"

double constexpr PI = std::numbers::pi;


namespace render {

  pov::pov(parse::config const & cfg) :
          posicion{cfg.camera_position},
          destino{cfg.camera_target},
          norte{cfg.camera_north},
          angulo{cfg.field_of_view * PI / 180},
          tamanio_imagen{cfg.image_width,
                        (cfg.image_width * cfg.aspect_length / cfg.aspect_width)},
          semilla{cfg.ray_rng_seed} {

    tamanio_ventana = {c_anchura_ventana(), c_altura_ventana()};

    vector_focal = c_vector_focal();
    distancia_focal = c_distancia_focal();
    director_vf = c_director_vf();
    director_u = c_director_u();
    director_v = c_director_v();
    vector_ph = c_vector_h();
    vector_pv = c_vector_v();

    c_origen_ventana();
  }

  double pov::c_altura_px() const {
    return tamanio_imagen.at(1);
  }

  vector pov::c_vector_focal() const {
    return posicion - destino;
  }

  double pov::c_distancia_focal() const {
    return c_vector_focal().magnitude();
  }

  double pov::c_altura_ventana() const {
    return 2 * std::tan(angulo / 2) * c_distancia_focal();
  }

  double pov::c_anchura_ventana() const {
    const double aspect_ratio =
        static_cast<double>(tamanio_imagen[0]) / static_cast<double>(tamanio_imagen[1]);
    return c_altura_ventana() * aspect_ratio;
  }

  vector pov::c_director_vf() const {
    return c_vector_focal().normalize();
  }

  vector pov::c_director_u() const {
    const vector vf = c_director_vf();
    const vector u  = vf.cross_product(norte);
    return u.normalize();
  }

  vector pov::c_director_v() const {
    const vector vf = c_director_vf();
    const vector u  = c_director_u();
    return vf.cross_product(u);
  }

  vector pov::c_vector_h() const {
    const vector u       = c_director_u();
    const double ancho_v = c_anchura_ventana();
    return u.scalar_multiply(ancho_v);
  }

  vector pov::c_vector_v() const {
    const vector v      = c_director_v().invert();
    const double alto_v = c_altura_ventana();
    return v.scalar_multiply(alto_v);
  }

  vector pov::c_desplazamiento_x() const {
    const vector horizontal = c_vector_h();
    return horizontal.scalar_division(tamanio_imagen[0]);
  }

  vector pov::c_desplazamiento_y() const {
    const vector vertical = c_vector_v();
    return vertical.scalar_division(tamanio_imagen[1]);
  }

  void pov::c_origen_ventana() {
    const vector suma_vectores        = c_vector_h() + c_vector_v();
    const vector suma_desplazamientos = c_desplazamiento_x() + c_desplazamiento_y();
    origen                      = posicion -
                                  c_vector_focal() -
                                  suma_vectores.scalar_multiply(0.5) +
                                  suma_desplazamientos.scalar_multiply(0.5);
  }

}  // namespace render
