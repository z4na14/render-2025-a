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

    vector_focal = c_vector_focal();
    distancia_focal = c_distancia_focal();

    tamanio_ventana = {c_anchura_ventana(), c_altura_ventana()};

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
    return vector_focal.magnitude();
  }

  double pov::c_altura_ventana() const {
    return 2.0 * std::tan(angulo / 2.0) * distancia_focal;
  }

  double pov::c_anchura_ventana() const {
    const double aspect_ratio =
        static_cast<double>(tamanio_imagen[0]) / static_cast<double>(tamanio_imagen[1]);
    return c_altura_ventana() * aspect_ratio;
  }

  vector pov::c_director_vf() const {
    return vector_focal.normalize();
  }

  vector pov::c_director_u() const {
    const vector cross = norte.cross_product(director_vf);
    return cross.normalize();
  }

  vector pov::c_director_v() const {
    return director_vf.cross_product(director_u);
  }

  vector pov::c_vector_h() const {
    return director_u.scalar_multiply(tamanio_ventana[0]);
  }

  vector pov::c_vector_v() const {
    return director_v.scalar_multiply(-tamanio_ventana[1]);
  }

  vector pov::c_desplazamiento_x() const {
    return vector_ph.scalar_division(static_cast<double>(tamanio_imagen[0]));
  }

  vector pov::c_desplazamiento_y() const {
    return vector_pv.scalar_division(static_cast<double>(tamanio_imagen[1]));
  }

  void pov::c_origen_ventana() {
    const vector delta_x = c_desplazamiento_x();
    const vector delta_y = c_desplazamiento_y();

    origen = posicion
           - vector_focal
           - vector_ph.scalar_multiply(0.5)
           - vector_pv.scalar_multiply(0.5)
           + delta_x.scalar_multiply(0.5)
           + delta_y.scalar_multiply(0.5);
  }

}  // namespace render
