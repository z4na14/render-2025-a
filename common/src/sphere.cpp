// TODO fix sphere calculations
#include "sphere.hpp"

#include "sphere.hpp"

namespace objects {

  int sphere_count = 0;

  // Algoritmo de intersección rayo-esfera
  [[nodiscard]] render::intersection intersect(render::ray const & ray,
                                               double min_distance = 1e-3) {
    render::intersection result;

    // rc = C - Or (vector del origen del rayo al centro de la esfera)
    render::vector const center = get_center();
    render::vector const rc     = center - ray.origin;

    // Coeficientes de la ecuación de segundo grado
    double const a            = ray.direction.scalar_product(ray.direction);  // a = dr · dr
    double const b            = 2.0 * ray.direction.scalar_product(rc);       // b = 2(dr · rc)
    double const r            = get_radius();
    double const c            = rc.scalar_product(rc) - r * r;  // c = rc · rc - r²
    double const discriminant = b * b - 4.0 * a * c;            // Discriminante: b² - 4ac
    if (discriminant < 0.0) {
      return result;
    }

    // Calcular las dos posibles soluciones y elegir la más cercana
    double lambda1 = (-b - std::sqrt(discriminant)) / (2.0 * a);
    double lambda2 = (-b + std::sqrt(discriminant)) / (2.0 * a);
    double lambda  = -1.0;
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

};  // namespace objects
