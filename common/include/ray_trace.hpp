#ifndef RAY_TRACE_HPP
#define RAY_TRACE_HPP

#include "config.hpp"
#include "pov.hpp"
#include "scenario.hpp"

namespace render {

  void calculate_colors(pov const & pov, parse::config const & cfg,
                        parse::scene_context const & scene);

  void save_color(double r, double g, double b, double inv_gamma);

  struct ray {
    vector origin;     // Ray origin (Or)
    vector direction;  // Ray direction (dr)

    ray(vector const & o, vector const & d) : origin{o}, direction{d} { }

    // Origin for the next ray
    [[nodiscard]] vector at(double const lambda) const {
      return origin + direction.scalar_multiply(lambda);
    }
  };

}  // namespace render

#endif  // RAY_TRACE_HPP
