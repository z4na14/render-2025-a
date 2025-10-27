#ifndef SPHERE_HPP
#define SPHERE_HPP

#include <cmath>
#include <stdexcept>

#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace objects {

  extern int sphere_count;

  class sphere : public shape {
    double r;

  public:
    int id;

    [[nodiscard]] double get_radius() const { return r; }

    sphere(double const dx, double const dy, double const dz, double const dr)
        : shape{dx, dy, dz}, r{dr}, id(sphere_count++) {
      if (dr <= 0) {
        throw std::invalid_argument("sphere::sphere: Radius must be positive");
      }
    }

    // Método para obtener el centro de la esfera
    [[nodiscard]] render::vector get_center() const { return render::vector{x, y, z}; }

    // Método para obtener el radio
    [[nodiscard]] double get_radius() const { return r; }

    // Algoritmo de intersección rayo-esfera según sección 3.4.1
    [[nodiscard]] render::intersection intersect(render::ray const & ray,
                                                 double min_distance = 1e-3) const {
      render::intersection result;

      // rc = C - Or (vector del origen del rayo al centro de la esfera)
      render::vector const center = get_center();
      render::vector const rc     = center - ray.origin;

      // Coeficientes de la ecuación de segundo grado
      // a = dr · dr
      double const a = ray.direction.scalar_product(ray.direction);

      // b = 2(dr · rc)
      double const b = 2.0 * ray.direction.scalar_product(rc);

      // c = rc · rc - r²
      double const c = rc.scalar_product(rc) - r * r;

      // Discriminante: b² - 4ac
      double const discriminant = b * b - 4.0 * a * c;

      // Si el discriminante es negativo, no hay intersección
      if (discriminant < 0.0) {
        return result;
      }

      // Calcular las dos posibles soluciones
      double const sqrt_discriminant = std::sqrt(discriminant);
      double lambda1                 = (-b - sqrt_discriminant) / (2.0 * a);
      double lambda2                 = (-b + sqrt_discriminant) / (2.0 * a);

      // Elegir la intersección más cercana que esté por encima del umbral
      double lambda = -1.0;
      if (lambda1 > min_distance) {
        lambda = lambda1;
      } else if (lambda2 > min_distance) {
        lambda = lambda2;
      }

      // Si no hay intersección válida
      if (lambda < min_distance) {
        return result;
      }

      // Calcular los datos de la intersección
      result.hit      = true;
      result.distance = lambda;
      result.position = ray.at(lambda);

      // Vector normal: dn = (I - C) / r
      render::vector const outward_normal = (result.position - center).scalar_division(r);

      // Establecer el sentido de la normal
      result.set_face_normal(ray, outward_normal);

      return result;
    }
  };

}  // namespace objects

#endif
