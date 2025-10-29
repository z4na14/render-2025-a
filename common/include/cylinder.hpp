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

    // Posición que define la base superior
    [[nodiscard]] render::vector cylinder_upper_base() const {
      // El vector 'direction' ya representa la altura total.
      // Para obtener el centro de la base, solo hay que sumarle la mitad.
      return coordinates + direction.normalize().scalar_multiply(direction.magnitude() / 2);
    }

    // Posición que define la base inferior
    [[nodiscard]] render::vector cylinder_lower_base() const {
      return coordinates - direction.normalize().scalar_multiply(direction.magnitude() / 2);
    }

    [[nodiscard]] static render::vector perpendicular(render::vector const & a,
                                                          render::vector const & b) {
      // Calcula la proyección de 'a' sobre 'b' y la resta de 'a'

      // (a · b)
      double const a_dot_b = a.scalar_product(b);
      // (b · b)
      double const b_dot_b = b.scalar_product(b);

      // Evitar división por cero si el vector 'b' es (0,0,0)
      if (std::abs(b_dot_b) < 1e-9) {
        return a;
      }

      // b * ( (a · b) / (b · b) )
      render::vector const projection = b.scalar_multiply(a_dot_b / b_dot_b);

      // a - Proyección
      return a - projection;
    }

    cylinder(double const dx, double const dy, double const dz, double const dr,
                 render::vector const & dir_vec) :
            shape{dx, dy, dz}, r{dr}, direction{dir_vec} {
      if (dr < 0) {
        throw std::invalid_argument("cylinder::cylinder: Radius must be positive");
      }
    }

    static void cylinder_intersections(std::vector<cylinder> const & cylinders, render::ray & ray,
                                       render::vector const & ray_origin);
  };

}  // namespace objects

#endif  // CILINDER_HPP
