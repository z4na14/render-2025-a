#include "cylinder.hpp"
#include "vector.hpp"

namespace {

  // Position that defines upper base
  render::vector cylinder_upper_base(render::vector center, render::vector axis) {
    double height = axis.magnitude();
    return center + axis.scalar_multiply(height / 2);
  }

  // Position that defines lower base
  render::vector cylinder_lower_base(render::vector center, render::vector axis) {
    double height = axis.magnitude();
    return center - axis.scalar_multiply(height / 2);
  }

}  // namespace

namespace objects {

  int cylinder_count = 0;

  double cylinder_bases(std::vector<cylinder> const & cylinders, render::vector pixel_pos,
                        render::vector ray_dir) {
    double min_distance = 1'000'000;  // start with 10^8

    for (cylinder const & cylinder : cylinders) {
      render::vector upper_base = cylinder_upper_base(cylinder.coordinates, cylinder.direction);
      render::vector lower_base = cylinder_lower_base(cylinder.coordinates, cylinder.direction);

      render::vector ray_upper_base = upper_base - pixel_pos;
      render::vector ray_lower_base = lower_base - pixel_pos;

      double distance_upper = ray_upper_base.scalar_product(ray_dir);
      double distance_lower = ray_lower_base.scalar_product(ray_dir);

      // Find the closest base of this cylinder
      if (distance_upper > 0) {
        min_distance = std::min(min_distance, distance_upper);
      }
      if (distance_lower > 0) {
        min_distance = std::min(min_distance, distance_lower);
      }
    }

    return min_distance;
  }

}  // namespace objects

// namespace objects
