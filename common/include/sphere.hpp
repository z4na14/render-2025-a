#ifndef SPHERE_HPP
#define SPHERE_HPP

#include <cmath>
#include <stdexcept>

#include "ray.hpp"
#include "shape.hpp"

namespace objects {

  struct sphere : shape {
    double r;

    sphere(double const dx, double const dy, double const dz, double const dr)
        : shape{dx, dy, dz}, r{dr} {
      if (dr <= 0) {
        throw std::invalid_argument("sphere::sphere: Radius must be positive");
      }
    }

    // Método para obtener el radio
    [[nodiscard]] double get_radius() const { return r; }

    // Procesa todas las esferas y actualiza el rayo con la intersección más cercana
    static void sphere_intersect(std::vector<sphere> const & spheres, render::ray & ray,
                                 render::vector pixel_pos);
  };

};  // namespace objects
#endif
