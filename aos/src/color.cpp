#include <cmath>
#include <gsl/gsl>
#include <vector>

#include "color_aos.hpp"
#include "ray_trace.hpp"
#include "vector.hpp"

namespace render {

  void save_color(vector const & rgb, double const inv_gamma) {
    // Se les aplica la correción de gamma y se normaliza a 8 bits
    int const r_corr = gsl::narrow_cast<int>(std::pow(rgb.x, inv_gamma) * 255);
    int const g_corr = gsl::narrow_cast<int>(std::pow(rgb.y, inv_gamma) * 255);
    int const b_corr = gsl::narrow_cast<int>(std::pow(rgb.z, inv_gamma) * 255);

    get_vector_aos().push_back({r_corr, g_corr, b_corr});
  }

}  // namespace render
