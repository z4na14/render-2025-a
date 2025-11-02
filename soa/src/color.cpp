#include <algorithm>
#include <cmath>
#include <gsl/gsl>
#include <vector>

#include "color_soa.hpp"
#include "ray_trace.hpp"
#include "vector.hpp"

namespace render {

  void save_color(vector const & rgb, double const inv_gamma) {
    // Se les aplica la correción de gamma y se normaliza a 8 bits
    double const r_clamped = std::max(0.0, rgb.x);
    double const g_clamped = std::max(0.0, rgb.y);
    double const b_clamped = std::max(0.0, rgb.z);

    int const r_corr = gsl::narrow_cast<int>(std::pow(r_clamped, inv_gamma) * 255);
    int const g_corr = gsl::narrow_cast<int>(std::pow(g_clamped, inv_gamma) * 255);
    int const b_corr = gsl::narrow_cast<int>(std::pow(b_clamped, inv_gamma) * 255);

    get_structure_soa().r.push_back(r_corr);
    get_structure_soa().g.push_back(g_corr);
    get_structure_soa().b.push_back(b_corr);
  }

}  // namespace render
