#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>

#include "color_soa.hpp"
#include "ray_trace.hpp"


namespace render {

  color_storage structure_soa = {};

  void save_color(int const r, int const g, int const b, double const inv_gamma) {
    // Se les aplica la correción de gamma y se normaliza a 8 bits
    const int r_corr = gsl::narrow_cast<int>(std::pow(r, inv_gamma) * 255);
    const int g_corr = gsl::narrow_cast<int>(std::pow(g, inv_gamma) * 255);
    const int b_corr = gsl::narrow_cast<int>(std::pow(b, inv_gamma) * 255);

    structure_soa.r.push_back(r_corr);
    structure_soa.g.push_back(g_corr);
    structure_soa.b.push_back(b_corr);
  }

}  // namespace render
