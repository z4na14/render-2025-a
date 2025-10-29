#include "sphere.hpp"
#include "shape.hpp"
#include <cmath>
#include <vector>
#include "ray.hpp"
#include "vector.hpp"

namespace objects {
  void sphere::sphere_intersect(std::vector<sphere> const & spheres, render::ray & ray,
                                render::vector const & ray_origin) {
    for (sphere const & sph : spheres) {
      render::vector const rc = ray_origin - sph.coordinates;

      double const a = ray.direction.scalar_product(ray.direction);
      double const b = 2.0 * ray.direction.scalar_product(rc);
      double const c = rc.scalar_product(rc) - sph.r * sph.r;
      double const discriminant = b * b - 4.0 * a * c;

      if (discriminant < 0.0) {
        continue;
      }

      double const sqrt_discriminant = std::sqrt(discriminant);
      double const lambda1 = (-b - sqrt_discriminant) / (2.0 * a);
      double const lambda2 = (-b + sqrt_discriminant) / (2.0 * a);

      double lambda = -1.0;
      if (lambda1 > MIN_DISTANCE) {
        lambda = lambda1;
      } else if (lambda2 > MIN_DISTANCE) {
        lambda = lambda2;
      } else {
        continue;
      }

      // Calcular normal en el punto de intersección
      render::vector const intersection_point = ray_origin + ray.direction.scalar_multiply(lambda);
      render::vector const normal = (intersection_point - sph.coordinates).scalar_division(sph.r);

      render::assign_ray(ray, lambda, normal, sph.material);
    }
  }
}