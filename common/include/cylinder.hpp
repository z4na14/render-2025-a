#ifndef CILINDER_HPP
#define CILINDER_HPP

#include <stdexcept>

#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"
double constexpr MIN_DENOM = 0.00000001;

namespace objects {

  struct cylinder : shape {
    double r;
    render::vector direction;

    [[nodiscard]] static render::vector perpendicular(render::vector const & a,
                                                      render::vector const & b) {
      // Calcula la proyección de 'a' sobre 'b' y la resta de 'a'
      // La b debe estar ya normalizada
      // (a · b)
      double const a_dot_b = a.scalar_product(b);

      // b * (a · b)
      render::vector const projection = b.scalar_multiply(a_dot_b);

      // a - Proyección
      return a - projection;
    }

    cylinder(double const dx, double const dy, double const dz, double const dr):
        shape{dx, dy, dz}, r{dr}, 
        direction{render::vector{1, 0, 0}} {
      if (dr < 0) {
        throw std::invalid_argument("cylinder::cylinder: Radius must be positive");
      }
    }

    static void cylinder_intersections(std::vector<cylinder> const & cylinders, render::ray & ray,
                                       render::vector const & ray_origin);
  };

}  // namespace objects

#endif  // CILINDER_HPP
