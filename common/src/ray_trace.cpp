#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <gsl/gsl>
#include <iostream>
#include <vector>

#include "config.hpp"
#include "cylinder.hpp"
#include "logging.hpp"
#include "pov.hpp"
#include "ray_trace.hpp"
#include "scenario.hpp"
#include "sphere.hpp"
#include "vector.hpp"

int constexpr GRAD_NORM_VAL = 1'000;

namespace {

  // Precalculate gradient values
  std::array<render::vector, GRAD_NORM_VAL * 2 + 1> background_gradient{};

  void precalculate_background_gradient(parse::config const & cfg) {
    constexpr size_t iter_max_val = static_cast<size_t>(GRAD_NORM_VAL) * 2 + 1;
    for (size_t i = 0; i < iter_max_val; ++i) {
      double const d_y          = (gsl::narrow_cast<double>(i) / GRAD_NORM_VAL) - 1.0;
      double const m            = (d_y + 1.0) / 2.0;
      background_gradient.at(i) = cfg.background_light_color.scalar_multiply(1.0 - m) +
                                  cfg.background_dark_color.scalar_multiply(m);
    }
  }

  [[nodiscard]] render::vector get_background_color(double dir_y) {
    // Clamp dir_y al rango [-1, 1]
    dir_y = std::max(dir_y, -1.0);
    dir_y = std::min(dir_y, 1.0);

    // Convertir de [-1, 1] a [0, 2*GRAD_NORM_VAL]
    double const idx    = (dir_y + 1.0) * GRAD_NORM_VAL;
    size_t const y_grad = static_cast<size_t>(idx);

    // Asegurar que no nos salimos del array
    size_t const safe_idx =
        (y_grad >= background_gradient.size()) ? background_gradient.size() - 1 : y_grad;

    return background_gradient.at(safe_idx);
  }

}  // namespace

namespace render {

  void calculate_colors(pov const & pov_data, parse::config const & cfg) {
    precalculate_background_gradient(cfg);

    util::log(std::cout, std::format("Tamaño imagen (w x h): {} x {}", pov_data.tamanio_imagen[0],
                                     pov_data.tamanio_imagen[1]));
    util::log(std::cout, std::format("Posición cámara: ({}, {}, {})", pov_data.posicion.x,
                                     pov_data.posicion.y, pov_data.posicion.z));
    util::log(std::cout, std::format("Origen ventana: ({}, {}, {})", pov_data.origen.x,
                                     pov_data.origen.y, pov_data.origen.z));

    vector const delta_x = pov_data.vector_ph.scalar_division(pov_data.tamanio_imagen[0]);
    vector const delta_y = pov_data.vector_pv.scalar_division(pov_data.tamanio_imagen[1]);

    util::log(std::cout, std::format("Delta_x mag: {}", delta_x.magnitude()));
    util::log(std::cout, std::format("Delta_y mag: {}", delta_y.magnitude()));

    for (int fila = 0; fila < pov_data.tamanio_imagen[1]; ++fila) {
      for (int col = 0; col < pov_data.tamanio_imagen[0]; ++col) {
        vector const pixel_pos =
            pov_data.origen + delta_x.scalar_multiply(col) + delta_y.scalar_multiply(fila);

        vector const ray_dir_unnorm = pixel_pos - pov_data.posicion;
        vector const ray_dir        = ray_dir_unnorm.normalize();

        vector const base_color = get_background_color(ray_dir.y);

        save_color(base_color.x, base_color.y, base_color.z, 1.0 / cfg.gamma);
      }
    }
  }

}  // namespace render

// TODO fix sphere calculations
/* #include "sphere.hpp"

#include "sphere.hpp"

namespace objects {

  int sphere_count = 0;

// Algoritmo de intersección rayo-esfera
  [[nodiscard]] render::intersection intersect(render::ray const & ray,
                                               double min_distance = 1e-3) {
    render::intersection result;

    // rc = C - Or (vector del origen del rayo al centro de la esfera)
    render::vector const center = get_center();
    render::vector const rc     = center - ray.origin;

    // Coeficientes de la ecuación de segundo grado
    double const a            = ray.direction.scalar_product(ray.direction);  // a = dr · dr
    double const b            = 2.0 * ray.direction.scalar_product(rc);       // b = 2(dr · rc)
    double const r            = get_radius();
    double const c            = rc.scalar_product(rc) - r * r;  // c = rc · rc - r²
    double const discriminant = b * b - 4.0 * a * c;            // Discriminante: b² - 4ac
    if (discriminant < 0.0) {
      return result;
    }

    // Calcular las dos posibles soluciones y elegir la más cercana
    double lambda1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double lambda2 = (-b + std::sqrt(discriminant)) / (2.0 * a);
    double lambda  = -1.0;
    if (lambda1 > min_distance) {
      lambda = lambda1;
    } else if (lambda2 > min_distance) {
      lambda = lambda2;
    }

    // Si no hay intersección válida
    if (lambda < min_distance) {
      return result;
    }

    // Calcular los datos de la intersección
    result.hit      = true;
    result.distance = lambda;
    result.position = ray.at(lambda);

    // Vector normal: dn = (I - C) / r
    render::vector const outward_normal = (result.position - center).scalar_division(r);

    // Establecer el sentido de la normal
    result.set_face_normal(ray, outward_normal);

    return result;
  }

};  // namespace objects
*/
