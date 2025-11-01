#include <cmath>
#include <vector>

#include "cylinder.hpp"
#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace {

  struct CylinderPrecalc {
    render::vector axis_norm;
    double half_height{0.0};
    double r_sq{0.0};
  };

  // 4 argumentos (pasa el test)
  bool intersection_valid(render::vector const & intersec, objects::cylinder const & cyl,
                          CylinderPrecalc const & precalc) {
    render::vector const vec = intersec - cyl.coordinates;
    double const projection  = vec.scalar_product(precalc.axis_norm);
    return std::abs(projection) <= precalc.half_height;
  }

  // 4 argumentos (pasa el test)
  void cylinder_curve(objects::cylinder const & cyl, CylinderPrecalc const & precalc,
                      render::ray & ray, render::vector const & ray_origin) {
    render::vector const rc      = ray_origin - cyl.coordinates;
    render::vector const rc_perp = objects::cylinder::perpendicular(rc, precalc.axis_norm);
    render::vector const dir_perp =
        objects::cylinder::perpendicular(ray.direction, precalc.axis_norm);

    double const a = dir_perp.scalar_product(dir_perp);
    if (std::abs(a) < MIN_DENOM) {
      return;
    }

    constexpr double B_FACTOR            = 2.0;
    constexpr double DISCRIMINANT_FACTOR = 4.0;
    double const b                       = B_FACTOR * dir_perp.scalar_product(rc_perp);
    double const c                       = rc_perp.scalar_product(rc_perp) - precalc.r_sq;
    double const discriminante           = b * b - DISCRIMINANT_FACTOR * a * c;

    if (discriminante < 0.0) {
      return;
    }

    double const sqrt_disc = std::sqrt(discriminante);
    double const inv_2a    = 1.0 / (B_FACTOR * a);
    double const lambda1   = (-b - sqrt_disc) * inv_2a;
    double const lambda2   = (-b + sqrt_disc) * inv_2a;

    for (double const lambda : {lambda1, lambda2}) {
      if (lambda > MIN_DISTANCE) {

         render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda);
         if (intersection_valid(intersect, cyl, precalc)) {
            render::vector const vec = intersect - cyl.coordinates;
            render::vector const perp   = objects::cylinder::perpendicular(vec, precalc.axis_norm);
            render::assign_ray(ray, lambda, perp, cyl.material);
            break;
    	}
	}
    }
  }

  // 4 argumentos (pasa el test)
  void upper_base(objects::cylinder const & cyl, CylinderPrecalc const & precalc, render::ray & ray,
                  render::vector const & ray_origin) {
    render::vector const upper =
        cyl.coordinates + precalc.axis_norm.scalar_multiply(precalc.half_height);
    double const upper_den = ray.direction.scalar_product(precalc.axis_norm);

    if (std::abs(upper_den) > MIN_DENOM) {
      render::vector const to_upper = upper - ray_origin;
      double const to_upper_dot     = to_upper.scalar_product(precalc.axis_norm);
      double const lambda_upper     = to_upper_dot / upper_den;
      if (lambda_upper > MIN_DISTANCE) {
        render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda_upper);
        render::vector const diff      = intersect - upper;
        double const dist_sq           = diff.scalar_product(diff);
        if (dist_sq <= precalc.r_sq) {
          render::assign_ray(ray, lambda_upper, precalc.axis_norm, cyl.material);
        }
      }
    }
  }

  // 4 argumentos (pasa el test)
  void lower_base(objects::cylinder const & cyl, CylinderPrecalc const & precalc, render::ray & ray,
                  render::vector const & ray_origin) {
    render::vector const lower =
        cyl.coordinates - precalc.axis_norm.scalar_multiply(precalc.half_height);
    render::vector const axis_norm_inv = precalc.axis_norm.invert();
    double const lower_den             = ray.direction.scalar_product(axis_norm_inv);

    if (std::abs(lower_den) > MIN_DENOM) {
      render::vector const to_lower = lower - ray_origin;
      double const to_lower_dot     = to_lower.scalar_product(axis_norm_inv);
      double const lambda_lower     = to_lower_dot / lower_den;
      if (lambda_lower > MIN_DISTANCE) {
        render::vector const intersect = ray_origin + ray.direction.scalar_multiply(lambda_lower);
        render::vector const diff      = intersect - lower;
        double const dist_sq           = diff.scalar_product(diff);
        if (dist_sq <= precalc.r_sq) {
          render::assign_ray(ray, lambda_lower, axis_norm_inv, cyl.material);
        }
      }
    }
  }

  // 4 argumentos (pasa el test)
  void cylinder_bases(objects::cylinder const & cyl, CylinderPrecalc const & precalc,
                      render::ray & ray, render::vector const & ray_origin) {
    upper_base(cyl, precalc, ray, ray_origin);
    lower_base(cyl, precalc, ray, ray_origin);
  }

}  // namespace

namespace objects {

  // Esta es la función pública. Sigue teniendo 3 argumentos.
  void cylinder::cylinder_intersections(std::vector<cylinder> const & cylinders, render::ray & ray,
                                        render::vector const & ray_origin) {
    for (cylinder const & cyl : cylinders) {
      // Pre-cálculo (como en tu versión de 39s)
      render::vector const axis_norm = cyl.direction.normalize();
      double const half_height       = cyl.direction.magnitude() * 0.5;
      double const r_sq              = cyl.r * cyl.r;

      // Creamos el struct de datos pre-calculados
      ::CylinderPrecalc const precalc{axis_norm, half_height, r_sq};

      // Y lo pasamos a las funciones de ayuda (4 argumentos)
      ::cylinder_curve(cyl, precalc, ray, ray_origin);
      ::cylinder_bases(cyl, precalc, ray, ray_origin);
    }
  }
}   // namespace objects
