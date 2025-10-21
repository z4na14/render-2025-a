#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>

#include "color_soa.hpp"
#include "ray_trace.hpp"


namespace render {

  color_storage structure_soa = {};

  void save_color(int const r, int const g, int const b) {
    structure_soa.r.push_back(r);
    structure_soa.g.push_back(g);
    structure_soa.b.push_back(b);
  }

}  // namespace render
