#include <vector>
#include <gsl/gsl>
#include <cmath>

#include "color_aos.hpp"
#include "ray_trace.hpp"


namespace render {

  // TODO: Quitarle el const
  const std::vector<color_storage> vector_aos = {};
  void save_color(double const r, double const g, double const b, double const inv_gamma) {
    // Se les aplica la correción de gamma y se normaliza a 8 bits
    const int r_corr = gsl::narrow_cast<int>(std::pow(r, inv_gamma) * 255);
    const int g_corr = gsl::narrow_cast<int>(std::pow(g, inv_gamma) * 255);
    const int b_corr = gsl::narrow_cast<int>(std::pow(b, inv_gamma) * 255);

    vector_aos.push_back({r_corr, g_corr, b_corr});
  }

}  // namespace render
