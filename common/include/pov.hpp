#ifndef POV_HPP
#define POV_HPP

#include <numbers>
#include <random>
#include <array>

#include "config.hpp"
#include "vector.hpp"

namespace render {

  struct pov {
    vector posicion;     // Punto P que representa el punto de vista
    vector destino;      // Punto D que representa el punto de destino de la visión
    vector norte;        // Vector n que representa el vector norte de la visión
    double angulo{0.0};  // Ángulo del campo de visión (GRADOS). Requiere ser cambiado a radianes

    vector vector_focal;
    double distancia_focal{0.0};
    vector director_vf;
    vector director_u;
    vector director_v;
    vector vector_ph;
    vector vector_pv;

    [[nodiscard]] double c_altura_px() const { return tamanio_imagen[1]; }

    [[nodiscard]] double c_altura_ventana() const {
      return 2.0 * std::tan(angulo / 2.0) * distancia_focal;
    }

    [[nodiscard]] double c_anchura_ventana() const {
      double const aspect_ratio =
          static_cast<double>(tamanio_imagen[0]) / static_cast<double>(tamanio_imagen[1]);
      return c_altura_ventana() * aspect_ratio;
    }

    [[nodiscard]] vector c_director_vf() const { return vector_focal.normalize(); }

    [[nodiscard]] vector c_director_u() const {
      vector const cross = norte.cross_product(director_vf);
      return cross.normalize();
    }

    [[nodiscard]] vector c_director_v() const { return director_vf.cross_product(director_u); }

    [[nodiscard]] vector c_vector_h() const {
      return director_u.scalar_multiply(tamanio_ventana[0]);
    }

    [[nodiscard]] vector c_vector_v() const {
      return director_v.scalar_multiply(-tamanio_ventana[1]);
    }

    [[nodiscard]] vector c_desplazamiento_x() const {
      return vector_ph.scalar_division(tamanio_imagen[0]);
    }

    [[nodiscard]] vector c_desplazamiento_y() const {
      return vector_pv.scalar_division(tamanio_imagen[1]);
    }

    void c_origen_ventana() {
      vector const delta_x = c_desplazamiento_x();
      vector const delta_y = c_desplazamiento_y();

      origen = posicion -
               vector_focal -
               vector_ph.scalar_multiply(0.5) -
               vector_pv.scalar_multiply(0.5) +
               delta_x.scalar_multiply(0.5) +
               delta_y.scalar_multiply(0.5);
    }

    explicit pov(parse::config const & cfg)
        : posicion{cfg.camera_position},
          destino{cfg.camera_target},
          norte{cfg.camera_north},
          angulo{cfg.field_of_view * std::numbers::pi / 180},
          vector_focal{cfg.camera_position - cfg.camera_target},
          distancia_focal{vector_focal.magnitude()},
          tamanio_imagen{cfg.image_width, (cfg.image_width * cfg.aspect_length / cfg.aspect_width)},
          tamanio_ventana{0.0, 0.0},
          semilla{cfg.ray_rng_seed} {
      tamanio_ventana = {c_anchura_ventana(), c_altura_ventana()};
      director_vf     = c_director_vf();
      director_u      = c_director_u();
      director_v      = c_director_v();
      vector_ph       = c_vector_h();
      vector_pv       = c_vector_v();

      c_origen_ventana();
    }

    std::array<int, 2> tamanio_imagen;      // Tamaño de la ventana en pixeles (w x h)
    std::array<double, 2> tamanio_ventana;  // Tamaño de la ventana en unidades (w x h)

    std::mt19937_64 semilla;       // Semilla usada para generar números aleatorios
    vector origen{0.0, 0.0, 0.0};  // Punto de la esquina superior izquierda
  };

}  // namespace render

#endif
