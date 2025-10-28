#include "cylinder.hpp"
#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

namespace {

}  // namespace

namespace objects {

  void cylinder::cylinder_curve(std::vector<cylinder> const & cylinders, render::ray & rayo,
                                render::vector pixel_pos) {
    double distance = -1;

    for (cylinder const & cylinder : cylinders) {
      double const a = std::pow(perpendicular(rayo.direction, cylinder.direction).magnitude(), 2);
      render::vector const rc = pixel_pos - cylinder.coordinates;
      double const b          = perpendicular(rc, cylinder.direction)
                           .scalar_product(perpendicular(rayo.direction, cylinder.direction));
      double const c = std::pow(perpendicular(rc, cylinder.direction).magnitude(), 2) - cylinder.r;

      if (double const discriminante = std::pow(b, 2) - 4 * a * c; discriminante == 0)
      // Comprobar si hay intersección con cilindro
      {
        if (double const dist = (-b + std::sqrt(discriminante)) / (2 * a); dist > 0) {
          distance                      = dist;
          render::vector const intersec = pixel_pos + rayo.direction.scalar_multiply(dist);
          if (cylinder::intersection_valid(intersec, cylinder)) {
            render::vector const normal =
                perpendicular(intersec - cylinder.coordinates, cylinder.direction);
            render::assign_ray(rayo, dist, normal, cylinder.material);
          }
        }
      } else if (discriminante > 0) {
        double const distance_1 = (-b + std::sqrt(discriminante)) / (2 * a);
        if (double const distance_2 = (-b - std::sqrt(discriminante)) / (2 * a);
            distance_1 > 0 and distance_2 > 0)
        {
          distance                      = std::min(distance_1, distance_2);
          render::vector const intersec = pixel_pos + rayo.direction.scalar_multiply(distance);
          if (cylinder::intersection_valid(intersec, cylinder)) {
            render::vector const normal =
                perpendicular(intersec - cylinder.coordinates, cylinder.direction);
            render::assign_ray(rayo, distance, normal, cylinder.material);
          }
        }
      }
    }
  }

  bool cylinder::intersection_valid(render::vector const & intersec, cylinder const & cyl) {
    double const inter =
        cyl.direction.scalar_product((intersec - cyl.coordinates).cross_product(cyl.direction));
    // El punto de intersección está dentro del cilindro si 'inter' no supera la mitad de la
    // magnitud
    return inter <= cyl.direction.magnitude() / 2;
  }

  // Calcula la intersección de las bases del cilindro, configura el próximo rayo si sale de aqui
  void cylinder::cylinder_bases(std::vector<cylinder> const & cylinders, render::ray & ray,
                                render::vector const & pixel_pos) {
    for (cylinder const & cylinder : cylinders) {  // Calcula intersección para cada cilindro
      // Calcula los puntos que definen las bases
      render::vector const upper_base     = cylinder.cylinder_upper_base();
      render::vector const lower_base     = cylinder.cylinder_lower_base();
      render::vector const ray_upper_base = upper_base - pixel_pos;
      render::vector const ray_lower_base = lower_base - pixel_pos;
      // Calcula denominadores para comparar con el mínimo
      double const upper_den = ray.direction.scalar_product(cylinder.direction);
      double const lower_den = ray.direction.scalar_product(cylinder.direction.scalar_multiply(-1));
      // Comprueba los valores para actualizar parametros del rayo
      if (std::abs(upper_den) > MIN_DENOM) {
        double const distance_upper = ray_upper_base.scalar_product(ray.direction) / upper_den;
        if (distance_upper > 0 and
            distance_upper < ray.distance and
            (upper_base - ray.at(distance_upper)).magnitude() <=
                cylinder.r)  // Comprobación si la intersección es en el radio
        {
          render::assign_ray(ray, distance_upper, cylinder.direction, cylinder.material);
        }
      }
      if (std::abs(lower_den) > MIN_DENOM) {
        double const distance_lower = ray_lower_base.scalar_product(ray.direction) / lower_den;
        if (distance_lower > 0 and
            distance_lower < ray.distance and
            (lower_base - ray.at(distance_lower)).magnitude() <= cylinder.r)
        {
          render::assign_ray(ray, distance_lower, cylinder.direction.scalar_multiply(-1),
                             cylinder.material);
        }
      }
    }
  }

}  // namespace objects
