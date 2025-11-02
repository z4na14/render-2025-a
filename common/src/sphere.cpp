#include "sphere.hpp"
#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"
#include <cmath>
#include <vector>

namespace {

   render::vector calculate_rc(render::vector const & ray_origin, objects::sphere const & sph) {
      double const rc_x = ray_origin.x - sph.coordinates.x;
      double const rc_y = ray_origin.y - sph.coordinates.y;
      double const rc_z = ray_origin.z - sph.coordinates.z;
      render::vector const rc{rc_x, rc_y, rc_z};
      return rc;
   }

   double calculate_lambda(double const discriminant, double const a, double const b) {
      // Calcular sqrt y división una sola vez
      double const sqrt_discriminant = std::sqrt(discriminant);
      double const inv_2a                  = 1.0 / (2.0 * a);
      double const lambda1                 = (-b - sqrt_discriminant) * inv_2a;
      double const lambda2                 = (-b + sqrt_discriminant) * inv_2a;

      // Seleccionar la intersección válida más cercana
      double lambda = -1.0;
      if (lambda1 > MIN_DISTANCE) {
         lambda = lambda1;
      } else if (lambda2 > MIN_DISTANCE) {
         lambda = lambda2;
      }
      return lambda;
   }

}   // namespace

namespace objects {

   void sphere::sphere_intersect(std::vector<sphere> const & spheres, render::ray & ray,
                                                render::vector const & ray_origin) {
      double const dir_dot_dir = ray.direction.scalar_product(ray.direction);

      for (sphere const & sph : spheres) {
         render::vector const rc = calculate_rc(ray_origin, sph);
         double const dir_dot_rc = ray.direction.scalar_product(rc);
         double const rc_dot_rc   = rc.scalar_product(rc);

         double const r_sq = sph.r * sph.r;

         // Coeficientes de la ecuación cuadrática
         double const a                  = dir_dot_dir;
         double const b                  = 2.0 * dir_dot_rc;
         double const c                  = rc_dot_rc - r_sq;
         double const discriminant = b * b - 4.0 * a * c;
         if (discriminant < 0.0) {
            continue;
         }

         double const lambda = calculate_lambda(discriminant, a, b);
         if (lambda < MIN_DISTANCE) {
            continue;
         }

         // Cálculo del punto de intersección usando operaciones vectoriales
         render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda);

         // Cálculo de la normal usando operaciones vectoriales
         // Normal: (I - C) / r
         double const inv_r = 1.0 / sph.r;
         render::vector const normal = (intersect - sph.coordinates).scalar_multiply(inv_r);

         render::assign_ray(ray, lambda, normal, sph.material);
      }
   }

}   // namespace objects