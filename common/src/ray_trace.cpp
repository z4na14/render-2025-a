#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>
#include <cstddef>

#include "config.hpp"
#include "cylinder.hpp"
#include "logging.hpp"
#include "pov.hpp"
#include "scenario.hpp"
#include "sphere.hpp"
#include "vector.hpp"
#include "ray_trace.hpp"


int constexpr GRAD_NORM_VAL = 1000;

namespace {

  // Precalculate gradient values to avoid calculating multiple times
  std::array<render::vector, GRAD_NORM_VAL * 2 + 1> background_gradient {};
  void precalculate_background_gradient(parse::config const & cfg) {

    constexpr size_t iter_max_val = static_cast<size_t>(GRAD_NORM_VAL) * 2 + 1;

    for (size_t i = 0; i < iter_max_val; ++i) {
      const double d_y = gsl::narrow_cast<int>(i) - GRAD_NORM_VAL;
      const double promedio = (d_y/GRAD_NORM_VAL + 1) / 2;

      background_gradient.at(i) =
          cfg.background_light_color.scalar_multiply(1 - promedio) +
          cfg.background_dark_color.scalar_multiply(promedio);
    }
  }

  [[nodiscard]] double normalize_background_var(const double dy) {
    return (dy + 1) * GRAD_NORM_VAL;
  }

  [[nodiscard]] int normalize_color(const double color) {
    return gsl::narrow_cast<int>(color * 255);
  }
}

namespace render {

  // new (no estamos usando punteros tranquilo :D)

  void calculate_colors(pov const & pov, parse::scene_context const & scene, parse::config const & cfg){
    precalculate_background_gradient(cfg);

    // Diferenciales de movimiento para traversar por la ventana
    const double dx = pov.tamanio_ventana[0] / pov.tamanio_imagen[0];
    const double dy = pov.tamanio_ventana[1] / pov.tamanio_imagen[1];;

    util::log(std::cout, std::format("{}", scene.cylinders.capacity()));
    util::log(std::cout, std::format("{}", scene.spheres.capacity()));

    util::log(std::cout, std::format("dx: {}", dx));
    util::log(std::cout, std::format("dy: {}", dy));

    for (int i = 0; i < pov.tamanio_imagen.at(1); ++i) {
      for (int j = 0; j < pov.tamanio_imagen.at(0); ++j) {

        const vector curr_position = pov.origen +
                                     pov.vector_ph.scalar_multiply(j) +
                                     pov.vector_pv.scalar_multiply(i);

        const auto y_grad = static_cast<size_t>(normalize_background_var(
          curr_position.y < 0 ? curr_position.y/curr_position.magnitude() + pov.norte.y/pov.norte.magnitude() :
                                curr_position.y/curr_position.magnitude() - pov.norte.y/pov.norte.magnitude()));

        const int r = normalize_color(background_gradient.at(y_grad).x);
        const int g = normalize_color(background_gradient.at(y_grad).y);
        const int b = normalize_color(background_gradient.at(y_grad).z);

        save_color(r, g, b);
      }
    }
  }

}
