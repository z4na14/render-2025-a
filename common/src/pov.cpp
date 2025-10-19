#include <array>
#include <cmath>

#include "pov.hpp"
#include "config.hpp"
#include "scenario.hpp"


namespace render {

  pov::pov(parse::config const & cfg, parse::scene_context const & scene) :
          posicion{cfg.camera_position},
          destino{cfg.camera_target},
          norte{cfg.camera_north},
          angulo{cfg.field_of_view * M_PI / 180},
          tamanio_imagen{cfg.image_width,
                        (cfg.image_width * cfg.aspect_length / cfg.aspect_width)},
          semilla{cfg.ray_rng_seed} {

  }

  double pov::altura_px() const {
    return tamanio_imagen.at(1);
  }

  vector pov::vector_focal() const {
    return posicion - destino;
  }

  double pov::distancia_focal() const {
    return vector_focal().magnitude();
  }

  double pov::altura_ventana() const {
    return 2 * std::tan(angulo / 2) * distancia_focal();
  }

  double pov::anchura_ventana() const {
    const double aspect_ratio =
        static_cast<double>(tamanio_imagen[0]) / static_cast<double>(tamanio_imagen[1]);
    return altura_ventana() * aspect_ratio;
  }

  vector pov::director_vf() const {
    return vector_focal().normalize();
  }

  vector pov::director_u() const {
    const vector vf = director_vf();
    const vector u  = vf.cross_product(norte);
    return u.normalize();
  }

  vector pov::director_v() const {
    const vector vf = director_vf();
    const vector u  = director_u();
    return vf.cross_product(u);
  }

  vector pov::vector_h() const {
    const vector u       = director_u();
    const double ancho_v = anchura_ventana();
    return u.scalar_multiply(ancho_v);
  }

  vector pov::vector_v() const {
    const vector v      = director_v().invert();
    const double alto_v = altura_ventana();
    return v.scalar_multiply(alto_v);
  }

  vector pov::desplazamiento_x() const {
    const vector horizontal = vector_h();
    return horizontal.scalar_division(tamanio_imagen[0]);
  }

  vector pov::desplazamiento_y() const {
    const vector vertical = vector_v();
    return vertical.scalar_division(tamanio_imagen[1]);
  }

  void pov::origen_ventana() {
    const vector suma_vectores        = vector_h() + vector_v();
    const vector suma_desplazamientos = desplazamiento_x() + desplazamiento_y();
    origen                      = posicion -
                                  vector_focal() -
                                  suma_vectores.scalar_multiply(0.5) +
                                  suma_desplazamientos.scalar_multiply(0.5);
  }

}  // namespace render
