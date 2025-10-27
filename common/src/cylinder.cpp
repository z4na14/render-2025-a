#include "cylinder.hpp"
#include "vector.hpp"
#include <cmath>
#include <vector>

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

  render::vector perpendicular(render::vector a, render::vector b) {
    render::vector vec = a.scalar_multiply(b);
    return a - vec.scalar_multiply(a);
  }

}  // namespace

namespace objects {

  struct cylinder {
    double cylinder_bases(std::vector<cylinder> const & cylinders, render::vector pixel_pos,
                          render::vector ray_dir) {
      double min_distance = 1'000'000;  // start with infinity

      for (cylinder const & cylinder : cylinders) {
        render::vector upper_base =
            cylinder_upper_base(cylinder.return_coordinates(), cylinder.direction);
        render::vector lower_base =
            cylinder_lower_base(cylinder.return_coordinates(), cylinder.direction);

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

    double cylinder_curve(std::vector<cylinder> const & cylinders, render::vector pixel_pos,
                          render::vector ray_dir, render::vector ray_origin) {
      double distance = -1;

      for (cylinder const & cylinder : cylinders) {
        double a          = std::pow(perpendicular(ray_dir, cylinder.direction).magnitude(), 2);
        render::vector rc = ray_origin - cylinder.return_coordinates();
        double b          = perpendicular(rc, cylinder.direction)
                       .scalar_product(perpendicular(ray_dir, cylinder.direction));
        double c = std::pow((perpendicular, cylinder.direction).magnitude, 2) - cylinder.r;
        double discriminante = std::pow(b, 2) - 4 * a * c;

        if (discriminante == 0) {
          dist = (-b + std::sqrt(discriminante)) / (2 * a);
          if (dist > 0) {
            distance = dist;
          }
        }
      }
      else if (discriminante > 0) {
        double distance_1 = (-b + std::sqrt(discriminante)) / (2 * a);
        double distance_2 = (-b - std::sqrt(discriminante)) / (2 * a);
        if (distance_1 > 0 && distance_2 > 0) {
          distance = std::min(distance_1, distance_2);
        }
      }
      return distance;
    }

    bool intersection_valid(std::vector<double> intersec, cylinder const & cyl) {
      double inter = cyl.direction.scalar_product(
          (intersec - cyl.return_coordinates()).scalar_product(cyl.direction));
      if (inter > cyl.direction.magnitude() / 2) {
        return false;  // El punto de intersección está fuera del cilindro
      }
      return true;  // El punto de intersección está dentro del cilindro
    }
  }

}  // namespace objects
