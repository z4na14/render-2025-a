#ifndef CILINDER_HPP
#define CILINDER_HPP

#include <cmath>
#include <stdexcept>

#include "shape.hpp"
#include "vector.hpp"
double constexpr MIN_DENOM = 0.00000001;

namespace objects {

  struct cylinder : shape {
    double r;
    render::vector direction;

    // Position that defines upper base
    [[nodiscard]] render::vector cylinder_upper_base() const {
      const double height = direction.magnitude();
      return coordinates + direction.scalar_multiply(height / 2);
    }

    // Position that defines lower base
    [[nodiscard]] render::vector cylinder_lower_base() const {
      const double height = direction.magnitude();
      return coordinates - direction.scalar_multiply(height / 2);
    }

    cylinder(double const dx, double const dy, double const dz, double const dr):
        shape{dx, dy, dz}, r{dr}, 
        direction{render::vector{1, 0, 0}} {
      if (dr < 0) {
        throw std::invalid_argument("cylinder::cylinder: Radius must be positive");
      }
    }

    static double cylinder_bases(std::vector<cylinder> const & cylinders, render::vector const & pixel_pos,
                          render::vector const & ray_dir);

    static double cylinder_curve(std::vector<cylinder> const & cylinders, render::vector const & pixel_pos,
                          render::vector const & ray_dir, render::vector const & ray_origin);

    static bool intersection_valid(render::vector const & intersec, cylinder const & cyl);

  };

}  // namespace objects

#endif  // CILINDER_HPP
