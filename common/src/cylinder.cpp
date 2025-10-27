#include "cylinder.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {

  double assign_ray(render::ray ray, double min_distance, double distance,
                    objects::cylinder const & cylinder) {
    min_distance     = distance;
    ray.origin       = ray.at(distance);
    ray.direction    = cylinder.direction.scalar_multiply(-1);
    ray.intersection = true;
    return min_distance;
  }

}  // namespace

namespace objects {

  double cylinder::cylinder_curve(std::vector<cylinder> const & cylinders,
                                  render::vector const & pixel_pos, render::vector const & ray_dir,
                                  render::vector const & ray_origin) {
    double distance = -1;

    for (cylinder const & cylinder : cylinders) {
      double const a    = std::pow(perpendicular(ray_dir, cylinder.direction).magnitude(), 2);
      render::vector rc = ray_origin - cylinder.coordinates;
      double const b    = perpendicular(rc, cylinder.direction)
                           .scalar_product(perpendicular(ray_dir, cylinder.direction));
      double const c = std::pow(perpendicular(rc, cylinder.direction).magnitude(), 2) - cylinder.r;

      if (double const discriminante = std::pow(b, 2) - 4 * a * c; discriminante == 0) {
        if (double const dist = (-b + std::sqrt(discriminante)) / (2 * a); dist > 0) {
          distance = dist;
        }
      } else if (discriminante > 0) {
        double const distance_1 = (-b + std::sqrt(discriminante)) / (2 * a);
        if (double const distance_2 = (-b - std::sqrt(discriminante)) / (2 * a);
            distance_1 > 0 and distance_2 > 0)
        {
          distance = std::min(distance_1, distance_2);
        }
      }
    }
    return distance;
  }

  bool cylinder::intersection_valid(render::vector const & intersec, cylinder const & cyl) {
    double const inter =
        cyl.direction.scalar_product((intersec - cyl.coordinates).cross_product(cyl.direction));
    if (inter > cyl.direction.magnitude() / 2) {
      return false;  // El punto de intersección está fuera del cilindro
    }
    return true;  // El punto de intersección está dentro del cilindro
  }

  // Calcula la intersección de las bases del cilindro, configura el próximo rayo si sale de aqui
  void cylinder::cylinder_bases(std::vector<cylinder> const & cylinders, render::ray & ray) {
    double min_distance = 1e8;  // La distancia inicial será 10^8
    render::vector const closest_point;
    render::vector const closest_normal;
    for (cylinder const & cylinder : cylinders) {  // Calcula intersección para cada cilindro
      // Calcula los puntos que definen las bases
      render::vector const upper_base     = cylinder.cylinder_upper_base();
      render::vector const lower_base     = cylinder.cylinder_lower_base();
      render::vector const ray_upper_base = upper_base - ray.origin;
      render::vector const ray_lower_base = lower_base - ray.origin;
      // Calcula denominadores para comparar con el mínimo
      double const upper_den = ray.direction.scalar_product(cylinder.direction);
      double const lower_den = ray.direction.scalar_product(cylinder.direction.scalar_multiply(-1));
      // Comprueba los valores para actualizar parametros del rayo
      if (std::abs(upper_den) > MIN_DENOM) {
        double const distance_upper = ray_upper_base.scalar_product(ray.direction) / upper_den;
        if (distance_upper > 0 and
            distance_upper < min_distance and
            (upper_base - ray.at(distance_upper)).magnitude() <= cylinder.r)
        {
          min_distance = assign_ray(ray, min_distance, distance_upper, cylinder);
        }
      }
      if (std::abs(lower_den) > MIN_DENOM) {
        double const distance_lower = ray_lower_base.scalar_product(ray.direction) / lower_den;
        if (distance_lower > 0 and
            distance_lower < min_distance and
            (lower_base - ray.at(distance_lower)).magnitude() <= cylinder.r)
        {
          min_distance = assign_ray(ray, min_distance, distance_lower, cylinder);
        }
      }
    }
  }

}  // namespace objects
