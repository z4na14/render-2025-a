#include "cylinder.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

namespace {

  bool intersection_valid(render::vector const & intersec, objects::cylinder const & cyl) {
    render::vector const vec_to_center = intersec - cyl.coordinates;
    double const projection = vec_to_center.scalar_product(cyl.direction.normalize());
    double const half_height = cyl.direction.magnitude() / 2.0;
    return std::abs(projection) <= half_height;
  }

  void cylinder_curve(objects::cylinder const & cylinder, render::ray & ray,
                      render::vector const & ray_origin) {
    render::vector const rc = ray_origin - cylinder.coordinates;
    render::vector const rc_perp = objects::cylinder::perpendicular(rc, cylinder.direction);
    render::vector const dir_perp = objects::cylinder::perpendicular(ray.direction, cylinder.direction);

    double const a = dir_perp.scalar_product(dir_perp);

    if (std::abs(a) < MIN_DENOM) {
      return;
    }

    double const b = 2.0 * rc_perp.scalar_product(dir_perp);
    double const c = rc_perp.scalar_product(rc_perp) - cylinder.r * cylinder.r;

    double const discriminante = b * b - 4.0 * a * c;

    if (discriminante < 0.0) {
      return;
    }

    double const sqrt_disc = std::sqrt(discriminante);
    double const lambda1 = (-b - sqrt_disc) / (2.0 * a);
    double const lambda2 = (-b + sqrt_disc) / (2.0 * a);

    // Probar la intersección más cercana primero
    for (double const lambda : {lambda1, lambda2}) {
      if (lambda > MIN_DISTANCE) {
        render::vector const intersec = ray_origin + ray.direction.scalar_multiply(lambda);

        if (intersection_valid(intersec, cylinder)) {
          render::vector const normal =
              objects::cylinder::perpendicular(intersec - cylinder.coordinates, cylinder.direction).normalize();
          render::assign_ray(ray, lambda, normal, cylinder.material);
          break;
        }
      }
    }
  }

  void cylinder_bases(objects::cylinder const & cylinder, render::ray & ray,
                      render::vector const & ray_origin) {
    render::vector const upper_base = cylinder.cylinder_upper_base();
    render::vector const lower_base = cylinder.cylinder_lower_base();
    render::vector const axis_norm = cylinder.direction.normalize();

    // Base superior
    double const upper_den = ray.direction.scalar_product(axis_norm);
    if (std::abs(upper_den) > MIN_DENOM) {
      render::vector const to_upper = upper_base - ray_origin;
      double const lambda_upper = to_upper.scalar_product(axis_norm) / upper_den;

      if (lambda_upper > MIN_DISTANCE) {
        render::vector const intersec = ray_origin + ray.direction.scalar_multiply(lambda_upper);
        double const dist_from_center = (intersec - upper_base).magnitude();

        if (dist_from_center <= cylinder.r) {
          render::assign_ray(ray, lambda_upper, axis_norm, cylinder.material);
        }
      }
    }

    // Base inferior
    render::vector const axis_norm_inv = axis_norm.invert();
    double const lower_den = ray.direction.scalar_product(axis_norm_inv);
    if (std::abs(lower_den) > MIN_DENOM) {
      render::vector const to_lower = lower_base - ray_origin;
      double const lambda_lower = to_lower.scalar_product(axis_norm_inv) / lower_den;

      if (lambda_lower > MIN_DISTANCE) {
        render::vector const intersec = ray_origin + ray.direction.scalar_multiply(lambda_lower);
        double const dist_from_center = (intersec - lower_base).magnitude();

        if (dist_from_center <= cylinder.r) {
          render::assign_ray(ray, lambda_lower, axis_norm_inv, cylinder.material);
        }
      }
    }
  }

}

namespace objects {
  void cylinder::cylinder_intersections(std::vector<cylinder> const & cylinders, render::ray & ray,
                                        render::vector const & ray_origin) {
    for (cylinder const & cyl : cylinders) {
      cylinder_curve(cyl, ray, ray_origin);
      cylinder_bases(cyl, ray, ray_origin);
    }
  }
}