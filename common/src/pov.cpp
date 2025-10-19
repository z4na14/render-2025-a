#include "pov.hpp"
#include "config.hpp"
#include <array>
#include <cmath>

namespace render {

  pov::pov(parse::config cfg)
      : posicion{cfg.camera_position}, destino{cfg.camera_target}, norte{cfg.camera_north},
        angulo{cfg.field_of_view * M_PI / 180},
        tamanio_imagen{cfg.image_width, (cfg.image_width * cfg.aspect_length / cfg.aspect_width)},
        semilla{cfg.ray_rng_seed} { }

  double pov::altura_px() {
    return static_cast<double>(tamanio_imagen[1]);
  }

  vector pov::vector_focal() {
    return posicion - destino;
  }

  double pov::distancia_focal() {
    return vector_focal().magnitude();
  }

  double pov::altura_ventana() {
    return 2 * std::tan(angulo / 2) * distancia_focal();
  }

  double pov::anchura_ventana() {
    double aspect_ratio =
        static_cast<double>(tamanio_imagen[0]) / static_cast<double>(tamanio_imagen[1]);
    return altura_ventana() * aspect_ratio;
  }

  vector pov::director_vf() {
    return vector_focal().normalize();
  }

  vector pov::director_u() {
    vector vf = director_vf();
    vector u  = vf.cross_product(norte);
    return u.normalize();
  }

  vector pov::director_v() {
    vector vf = director_vf();
    vector u  = director_u();
    return vf.cross_product(u);
  }

  vector pov::vector_h() {
    vector u       = director_u();
    double ancho_v = anchura_ventana();
    return u.scalar_multiply(ancho_v);
  }

  vector pov::vector_v() {
    vector v      = director_v().invert();
    double alto_v = altura_ventana();
    return v.scalar_multiply(alto_v);
  }

  vector pov::desplazamiento_x() {
    vector horizontal = vector_h();
    return horizontal.scalar_division(tamanio_imagen[0]);
  }

  vector pov::desplazamiento_y() {
    vector vertical = vector_v();
    return vertical.scalar_division(tamanio_imagen[1]);
  }

  void pov::origen_ventana() {
    vector suma_vectores        = vector_h() + vector_v();
    vector suma_desplazamientos = desplazamiento_x() + desplazamiento_y();
    origen                      = posicion -
             vector_focal() -
             suma_vectores.scalar_multiply(0.5) +
             suma_desplazamientos.scalar_multiply(0.5);
  }

}  // namespace render
