#ifndef RAY_TRACE_HPP
#define RAY_TRACE_HPP

#include "config.hpp"
#include "pov.hpp"
#include "scenario.hpp"

namespace render {

  void calculate_colors(pov const & pov, parse::config const & cfg,
                        parse::scene_context const & scene);

  void save_color(double r, double g, double b, double inv_gamma);

}  // namespace render

#endif  // RAY_TRACE_HPP
