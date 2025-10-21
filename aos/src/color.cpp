#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>

#include "color_aos.hpp"
#include "ray_trace.hpp"


namespace render {

  std::vector<color_storage> vector_aos = {};

  void save_color(int const r, int const g, int const b) {
    vector_aos.push_back({r, g, b});
  }

}  // namespace render
