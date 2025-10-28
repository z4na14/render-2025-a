#include "sphere.hpp"

#include <cmath>
#include <vector>

#include "ray.hpp"
#include "vector.hpp"

namespace {

  constexpr double MIN_DISTANCE = 1e-3;

}  // namespace

namespace objects {

  // Algoritmo de intersección rayo-esfera
  void sphere::sphere_intersect(std::vector<objects::sphere> const & spheres, render::ray & ray,
                                render::vector pixel_pos) {
    for (objects::sphere const & sph : spheres) {
      render::vector const rc =
          sph.coordinates -
          pixel_pos;  // rc = C - Or (vector del origen del rayo al centro de la esfera)
      double const a            = ray.direction.scalar_product(ray.direction);  // a = dr · dr
      double const b            = 2.0 * ray.direction.scalar_product(rc);       // b = 2(dr · rc)
      double const radius       = sph.r;
      double const c            = rc.scalar_product(rc) - radius * radius;  // c = rc · rc - r²
      double const discriminant = b * b - 4.0 * a * c;  // Discriminante: b² - 4ac
      if (discriminant < 0.0) {
        continue;  // Si el discriminante es negativo, no hay intersección con esta esfera
      }
      // Calcular las dos posibles soluciones
      double const sqrt_discriminant = std::sqrt(discriminant);
      double const lambda1           = (-b - sqrt_discriminant) / (2.0 * a);
      double const lambda2           = (-b + sqrt_discriminant) / (2.0 * a);
      // Elegir la intersección más cercana que esté por encima del umbral
      double lambda = -1.0;
      if (lambda1 > MIN_DISTANCE) {
        lambda = lambda1;
      } else if (lambda2 > MIN_DISTANCE) {
        lambda = lambda2;
      }
      if (lambda < MIN_DISTANCE) {
        continue;
      }
      // Solo actualizar el rayo si esta intersección es más cercana que la actual
      if (lambda < ray.distance) {
        render::vector const hit_position =
            ray.at(lambda);  // Calcular la posición de la intersección: I = Or + dr·λ
        render::vector const outward_normal =
            (hit_position - sph.coordinates)
                .scalar_division(radius);  // Vector normal: dn = (I - C) / r
        bool const front_face       = ray.direction.scalar_product(outward_normal) < 0.0;
        render::vector const normal = front_face ? outward_normal : outward_normal.invert();
        // Actualizar el rayo con la nueva intersección más cercana
        render::assign_ray(ray, lambda, normal, sph.material);
      }
    }
  }

}  // namespace objects
