#ifndef RAY_TRACE_HPP
#define RAY_TRACE_HPP

#include "config.hpp"
#include "scenario.hpp"
#include "pov.hpp"


namespace render {

  void calculate_colors(render::pov const & pov,
                        parse::scene_context const & scene,
                        parse::config const & cfg);

  void save_color(int r, int g, int b);

}

#endif //RAY_TRACE_HPP
