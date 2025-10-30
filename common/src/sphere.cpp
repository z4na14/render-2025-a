#include "sphere.hpp"
#include "shape.hpp"
#include <cmath>
#include <vector>
#include "ray.hpp"
#include "vector.hpp"

namespace objects {
  void sphere::sphere_intersect(std::vector<sphere> const & spheres, render::ray & ray,
                                render::vector const & ray_origin) {

    // Optimización: precalcular productos escalares de la dirección del rayo
    double const dir_dot_dir = ray.direction.scalar_product(ray.direction);

    for (sphere const & sph : spheres) {
      // Optimización: calcular vector rc una vez
      double const rc_x = ray_origin.x - sph.coordinates.x;
      double const rc_y = ray_origin.y - sph.coordinates.y;
      double const rc_z = ray_origin.z - sph.coordinates.z;

      // Optimización: calcular productos escalares inline
      double const dir_dot_rc = ray.direction.x * rc_x +
                                ray.direction.y * rc_y +
                                ray.direction.z * rc_z;

      double const rc_dot_rc = rc_x * rc_x + rc_y * rc_y + rc_z * rc_z;

      double const r_sq = sph.r * sph.r;

      // Coeficientes de la ecuación cuadrática
      double const a = dir_dot_dir;
      double const b = 2.0 * dir_dot_rc;
      double const c = rc_dot_rc - r_sq;

      double const discriminant = b * b - 4.0 * a * c;

      if (discriminant < 0.0) {
        continue;
      }

      // Optimización: calcular sqrt y división una sola vez
      double const sqrt_discriminant = std::sqrt(discriminant);
      double const inv_2a = 1.0 / (2.0 * a);
      double const lambda1 = (-b - sqrt_discriminant) * inv_2a;
      double const lambda2 = (-b + sqrt_discriminant) * inv_2a;

      // Seleccionar la intersección válida más cercana
      double lambda = -1.0;
      if (lambda1 > MIN_DISTANCE) {
        lambda = lambda1;
      } else if (lambda2 > MIN_DISTANCE) {
        lambda = lambda2;
      } else {
        continue;
      }

      // Optimización: calcular punto de intersección y normal inline
      double const int_x = ray_origin.x + ray.direction.x * lambda;
      double const int_y = ray_origin.y + ray.direction.y * lambda;
      double const int_z = ray_origin.z + ray.direction.z * lambda;

      // Normal: (I - C) / r
      double const inv_r = 1.0 / sph.r;
      render::vector const normal{
        (int_x - sph.coordinates.x) * inv_r,
        (int_y - sph.coordinates.y) * inv_r,
        (int_z - sph.coordinates.z) * inv_r
      };

      render::assign_ray(ray, lambda, normal, sph.material);
    }
  }
}