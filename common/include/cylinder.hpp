#ifndef CILINDER_HPP
#define CILINDER_HPP

#include <stdexcept>

#include "shape.hpp"
#include "vector.hpp"

namespace objects {

  extern int cylinder_count;

  class cylinder : public shape {
    double r;

  public:
    int id;
    render::vector direction;

    [[nodiscard]] double get_radius() const { return r; }

    cylinder(double const dx, double const dy, double const dz, double const dr):
        shape{dx, dy, dz}, r{dr}, id(cylinder_count++),
        direction{render::vector{1, 0, 0}} {
      if (dr < 0) {
        throw std::invalid_argument("cylinder::cylinder: Radius must be positive");
      }
    }

    double cylinder_bases(std::vector<cylinder> const & cylinders, render::vector pixel_pos,
                          render::vector ray_dir);
  };

}  // namespace objects

#endif  // CILINDER_HPP
