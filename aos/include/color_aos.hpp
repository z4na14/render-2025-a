#ifndef COLOR_AOS_HPP
#define COLOR_AOS_HPP

#include <vector>

#include "pov.hpp"
#include "scenario.hpp"

namespace render {

  struct color_storage {
    int r, g, b;
  };

  std::vector<color_storage> vector_aos;

  void save_color(color_storage const & new_color);
  void calculate_colors(pov const & pov, parse::scene_context const & scene);

}  // namespace render
#endif
