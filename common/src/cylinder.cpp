#include "cylinder.hpp"
#include "vector.hpp"
#include <cmath>
#include <vector>

namespace {

  // TODO: to do xd
  cylinder_bases(objects::cylinder const & cylinder, render::ray ray){};

  // Position that defines lower base
  render::vector cylinder_lower_base(render::vector const & center, render::vector const & axis) {
    const double height = axis.magnitude();
    return center - axis.scalar_multiply(height / 2);
  }

  render::vector perpendicular(render::vector const & a, render::vector const & b) {
    const render::vector vec = a.cross_product(b);
    return a - vec.cross_product(a);
  }

}  // namespace

namespace objects {

    double cylinder::cylinder_bases(std::vector<cylinder> const & cylinders, render::vector const & pixel_pos,
                          render::vector const & ray_dir) {
      double min_distance = 1'000'000;  // start with infinity

      for (cylinder const & cylinder : cylinders) {
        render::vector upper_base = ;
            //cylinder_upper_base(cylinder.coordinates, cylinder.direction);
        render::vector lower_base = ;
            //cylinder_lower_base(cylinder.coordinates, cylinder.direction);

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

    double cylinder::cylinder_curve(std::vector<cylinder> const & cylinders, render::vector const & pixel_pos,
                          render::vector const & ray_dir, render::vector const & ray_origin) {
      double distance = -1;

      for (cylinder const & cylinder : cylinders) {
        const double a    = std::pow(perpendicular(ray_dir, cylinder.direction).magnitude(), 2);
        render::vector rc = ray_origin - cylinder.coordinates;
        const double b    = perpendicular(rc, cylinder.direction)
                                  .scalar_product(perpendicular(ray_dir, cylinder.direction));
        const double c    = std::pow(perpendicular(rc, cylinder.direction).magnitude(), 2) - cylinder.r;

        if (const double discriminante = std::pow(b, 2) - 4 * a * c      ;discriminante == 0) {
          if (const double dist = (-b + std::sqrt(discriminante)) / (2 * a) ;dist > 0) {
            distance = dist;
          }
        }

        else if (discriminante > 0) {
          const double distance_1 = (-b + std::sqrt(discriminante)) / (2 * a);
          if (const double distance_2 = (-b - std::sqrt(discriminante)) / (2 * a) ;distance_1 > 0 && distance_2 > 0) {
            distance = std::min(distance_1, distance_2);
          }
        }
      }
      return distance;
    }

    bool cylinder::intersection_valid(render::vector const & intersec, cylinder const & cyl) {
      const double inter = cyl.direction.scalar_product(
          (intersec - cyl.coordinates).cross_product(cyl.direction));
      if (inter > cyl.direction.magnitude() / 2) {
        return false;  // El punto de intersección está fuera del cilindro
      }
      return true;  // El punto de intersección está dentro del cilindro
    }

}  // namespace objects

