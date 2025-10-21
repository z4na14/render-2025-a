#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>

#include "config.hpp"
#include "cylinder.hpp"
#include "logging.hpp"
#include "pov.hpp"
#include "scenario.hpp"
#include "sphere.hpp"
#include "vector.hpp"
#include "ray_trace.hpp"


size_t constexpr GRAD_NORM_VAL = 1000;

namespace {

  // Precalculate gradient values to avoid calculating multiple times
  std::array<render::vector, GRAD_NORM_VAL * 2 + 1> background_gradient {};
  void precalculate_background_gradient(parse::config const & cfg) {
    constexpr size_t iter_max_val = GRAD_NORM_VAL * 2 + 1;

    for (size_t i = 0; i < iter_max_val; ++i) {
      const double d_y = gsl::narrow_cast<int>(i) - 1000;
      const double promedio = (d_y/1000 + 1) / 2;

      background_gradient.at(i) =
          cfg.background_dark_color.scalar_multiply(1 - promedio) +
          cfg.background_light_color.scalar_multiply(promedio);
    }
  }
}

namespace render {

  // new (no estamos usando punteros tranquilo :D)

  void calculate_colors(pov const & pov, parse::scene_context const & scene, parse::config const & cfg){
    precalculate_background_gradient(cfg);
    util::log(std::cout, std::format("{}", pov.tamanio_imagen.at(0)));
    util::log(std::cout, std::format("{}", scene.spheres.at(0).id));
    save_color(0, 0, 0);
  }

}
