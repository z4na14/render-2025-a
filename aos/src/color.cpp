#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>

#include "color_aos.hpp"
#include "config.hpp"
#include "cylinder.hpp"
#include "logging.hpp"
#include "pov.hpp"
#include "scenario.hpp"
#include "sphere.hpp"
#include "vector.hpp"


int constexpr GRAD_NORM_VAL = 1000;

namespace {

  // Precalculate gradient values to avoid calculating multiple times
  std::array<render::vector, GRAD_NORM_VAL * 2 + 1> background_gradient {};
  void precalculate_background_gradient(parse::config const & cfg) {
    size_t iter_max_val = std::static_cast<size_t>(GRAD_NORM_VAL * 2 + 1);

    for (size_t i = 0; i < ; ++i) {
      const int d_y = gsl::narrow_cast<int>(i) - 1000;
      double promedio = (d_y/1000 + 1) / 2;

      background_gradient.at(i) =
          cfg.background_dark_color.scalar_multiply(1 - promedio) +
          cfg.background_light_color.scalar_multiply(promedio);
    }
  }
}

namespace render {

  std::vector<color_storage> vector_aos = {};

  void calculate_colors(pov const & pov,
                        parse::scene_context const & scene,
                        parse::config const & cfg) {
    precalculate_background_gradient(cfg);
    vector_aos.push_back(color_storage{255, 255, 255});
    util::log(std::cout, std::format("{}", pov.tamanio_imagen.at(0)));
    util::log(std::cout, std::format("{}", scene.spheres.at(0).id));
  }

}  // namespace render
