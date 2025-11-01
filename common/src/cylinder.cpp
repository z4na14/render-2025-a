#include <cmath>
#include <vector>

#include "cylinder.hpp"
#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace {

  bool intersection_valid(render::vector const & intersec, objects::cylinder const & cyl,
                          render::vector const & axis_norm, double const half_height) {
    // Pasar axis_norm y half_height precalculados
    double const vec_x = intersec.x - cyl.coordinates.x;
    double const vec_y = intersec.y - cyl.coordinates.y;
    double const vec_z = intersec.z - cyl.coordinates.z;

    double const projection = vec_x * axis_norm.x + vec_y * axis_norm.y + vec_z * axis_norm.z;
    return std::abs(projection) <= half_height;
  }

  void cylinder_curve(objects::cylinder const & cylinder, render::ray & ray,
                      render::vector const & ray_origin) {
    double const height            = cylinder.direction.magnitude();
    render::vector const axis_norm = cylinder.direction.normalize();
    double const half_height       = height * 0.5;
    // Calcular rc
    render::vector const rc = ray_origin - cylinder.coordinates;
    // Calcular componente perpendicular de rc y sabemos que el eje ya esta normalizado
    render::vector const rc_perp = objects::cylinder::perpendicular(rc, axis_norm);
    // Calcular componente perpendicular de dirección
    render::vector const dir_perp = objects::cylinder::perpendicular(ray.direction, axis_norm);
    double const a = dir_perp.scalar_product(dir_perp);  // Coeficientes de la ecuación cuadrática
    if (std::abs(a) < MIN_DENOM) {
      return;
    }
    double const b             = 2.0 * dir_perp.scalar_product(rc_perp);
    double const r_sq          = cylinder.r * cylinder.r;
    double const c             = rc_perp.scalar_product(rc_perp) - r_sq;
    double const discriminante = b * b - 4.0 * a * c;
    if (discriminante < 0.0) {
      return;
    }
    double const sqrt_disc = std::sqrt(discriminante);
    double const inv_2a    = 1.0 / (2.0 * a);
    double const lambda1   = (-b - sqrt_disc) * inv_2a;
    double const lambda2   = (-b + sqrt_disc) * inv_2a;
    for (double const lambda : {lambda1, lambda2}) {  // Probar la intersección más cercana primero
      if (lambda > MIN_DISTANCE and lambda < ray.distance) {                    // Calcular intersección
        render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda);
        if (intersection_valid(intersect, cylinder, axis_norm, half_height)) {
          // Calcular normal perpendicular
          render::vector const vec    = intersect - cylinder.coordinates;
          render::vector const perp   = objects::cylinder::perpendicular(vec, axis_norm);
          render::vector const normal = perp.normalize();
          render::assign_ray(ray, lambda, normal, cylinder.material);
          break;
        }
      }
    }
  }

  void upper_base(render::ray & ray, render::vector const & ray_origin,
                  objects::cylinder const & cylinder) {
    // Base superior
    double const height            = cylinder.direction.magnitude();
    render::vector const axis_norm = cylinder.direction.normalize();
    double const half_height       = height * 0.5;
    render::vector const upper     = cylinder.coordinates + axis_norm.scalar_multiply(half_height);
    double const r_sq              = cylinder.r * cylinder.r;
    double const upper_den         = ray.direction.scalar_product(axis_norm);

    if (std::abs(upper_den) > MIN_DENOM) {
      render::vector const to_upper = upper - ray_origin;

      double const to_upper_dot = to_upper.scalar_product(axis_norm);

      double const lambda_upper = to_upper_dot / upper_den;

      if (lambda_upper > MIN_DISTANCE) {
        render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda_upper);

        render::vector const diff = intersect - upper;
        double const dist_sq      = diff.scalar_product(diff);

        if (dist_sq <= r_sq) {
          render::assign_ray(ray, lambda_upper, axis_norm, cylinder.material);
        }
      }
    }
  }

  void lower_base(render::ray & ray, render::vector const & ray_origin,
                  objects::cylinder const & cylinder) {
    // Base inferior
    double const height            = cylinder.direction.magnitude();
    render::vector const axis_norm = cylinder.direction.normalize();
    double const half_height       = height * 0.5;
    render::vector const lower     = cylinder.coordinates - axis_norm.scalar_multiply(half_height);
    double const r_sq              = cylinder.r * cylinder.r;

    render::vector const axis_norm_inv{-axis_norm.x, -axis_norm.y, -axis_norm.z};
    double const lower_den = ray.direction.scalar_product(axis_norm_inv);

    if (std::abs(lower_den) > MIN_DENOM) {
      render::vector const to_lower = lower - ray_origin;

      double const to_lower_dot = to_lower.scalar_product(axis_norm_inv);

      double const lambda_lower = to_lower_dot / lower_den;

      if (lambda_lower > MIN_DISTANCE) {
        render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda_lower);

        render::vector const diff = intersect - lower;
        double const dist_sq      = diff.scalar_product(diff);

        if (dist_sq <= r_sq) {
          render::assign_ray(ray, lambda_lower, axis_norm_inv, cylinder.material);
        }
      }
    }
  }

  void cylinder_bases(objects::cylinder const & cylinder, render::ray & ray,
                      render::vector const & ray_origin) {
    upper_base(ray, ray_origin, cylinder);
    lower_base(ray, ray_origin, cylinder);
  }

}  // namespace

namespace objects {

  void cylinder::cylinder_intersections(std::vector<cylinder> const & cylinders, render::ray & ray,
                                        render::vector const & ray_origin) {
    for (cylinder const & cyl : cylinders) {
      // Precalcular valores que se usan múltiples veces

      cylinder_curve(cyl, ray, ray_origin);
      cylinder_bases(cyl, ray, ray_origin);
    }
  }

}  // namespace objects
