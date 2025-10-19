#include <iostream>
#include <vector>
#include <array>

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
  std::array<render::vector, GRAD_NORM_VAL * 2 + 2> background_gradient {};
  void precalculate_background_gradient(parse::config const & cfg) {
    for (int i = -GRAD_NORM_VAL; i <= GRAD_NORM_VAL; ++i) {
      double promedio = (i/1000 + 1) / 2;
      // TODO: Esta mierda está mal casteada, pero me quiero ir a dormir :D
      // O me echo un lolete, lo que el cuerpo me pida
      background_gradient.at(std::abs(i+1000)) =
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
  }

}  // namespace render
