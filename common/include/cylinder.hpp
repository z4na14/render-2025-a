#ifndef CILINDER_HPP
#define CILINDER_HPP

#include <cmath>
#include <stdexcept>

#include "shape.hpp"
#include "vector.hpp"
double constexpr MIN_DENOM = 0.00000001;

namespace objects {

  class cylinder : public shape {
    double r;

  public:
    render::vector direction;

    [[nodiscard]] double get_radius() const { return r; }

    // Position that defines upper base
    [[nodiscard]] render::vector cylinder_upper_base() {
      double height = direction.magnitude();
      return coordinates + direction.scalar_multiply(height / 2);
    }

    // Position that defines lower base
    [[nodiscard]] render::vector cylinder_lower_base() {
      double height = direction.magnitude();
      return coordinates - direction.scalar_multiply(height / 2);
    }

    cylinder(double const dx, double const dy, double const dz, double const dr):
        shape{dx, dy, dz}, r{dr}, 
        direction{render::vector{1, 0, 0}} {
      if (dr < 0) {
        throw std::invalid_argument("cylinder::cylinder: Radius must be positive");
      }
    }

    double cylinder_distance(cylinder const & cylinder, render::vector pixel_pos,
                             render::vector ray_dir, double min_distance);
  };

}  // namespace objects

#endif  // CILINDER_HPP
