#ifndef COLOR_AOS_HPP
#define COLOR_AOS_HPP

#include <vector>

#include "pov.hpp"
#include "scenario.hpp"

namespace render {

  struct color_storage {
    int r, g, b;
  };

  extern std::vector<color_storage> vector_aos;

  void calculate_colors(pov const & pov,
                        parse::scene_context const & scene,
                        parse::config const & cfg);

}  // namespace render
#endif
