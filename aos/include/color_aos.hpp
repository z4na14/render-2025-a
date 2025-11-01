#ifndef COLOR_AOS_HPP
#define COLOR_AOS_HPP

#include <vector>
#include "vector.hpp"

namespace render {

  struct color_storage {
    int r, g, b;
  };

  inline std::vector<color_storage> & get_vector_aos() {
    static std::vector<color_storage> color;
    return color;
  }
  void save_color(vector const & rgb, double const inv_gamma);

}  // namespace render

#endif
