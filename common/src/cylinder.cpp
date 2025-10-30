#include "cylinder.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include <algorithm>
#include <cmath>
#include <vector>

namespace {

  // Optimización: inline para funciones auxiliares
  inline bool intersection_valid(render::vector const & intersec, objects::cylinder const & cyl,
                                  render::vector const & axis_norm, double const half_height) {
    // Optimización: pasar axis_norm y half_height precalculados
    double const vec_x = intersec.x - cyl.coordinates.x;
    double const vec_y = intersec.y - cyl.coordinates.y;
    double const vec_z = intersec.z - cyl.coordinates.z;

    double const projection = vec_x * axis_norm.x + vec_y * axis_norm.y + vec_z * axis_norm.z;
    return std::abs(projection) <= half_height;
  }

  void cylinder_curve(objects::cylinder const & cylinder, render::ray & ray,
                      render::vector const & ray_origin, render::vector const & axis_norm,
                      double const half_height) {

    // Optimización: calcular rc inline
    double const rc_x = ray_origin.x - cylinder.coordinates.x;
    double const rc_y = ray_origin.y - cylinder.coordinates.y;
    double const rc_z = ray_origin.z - cylinder.coordinates.z;

    // Calcular componente perpendicular de rc
    double const rc_dot_axis = rc_x * axis_norm.x + rc_y * axis_norm.y + rc_z * axis_norm.z;
    double const rc_perp_x = rc_x - axis_norm.x * rc_dot_axis;
    double const rc_perp_y = rc_y - axis_norm.y * rc_dot_axis;
    double const rc_perp_z = rc_z - axis_norm.z * rc_dot_axis;

    // Calcular componente perpendicular de dirección
    double const dir_dot_axis = ray.direction.x * axis_norm.x +
                                ray.direction.y * axis_norm.y +
                                ray.direction.z * axis_norm.z;
    double const dir_perp_x = ray.direction.x - axis_norm.x * dir_dot_axis;
    double const dir_perp_y = ray.direction.y - axis_norm.y * dir_dot_axis;
    double const dir_perp_z = ray.direction.z - axis_norm.z * dir_dot_axis;

    // Coeficientes de la ecuación cuadrática
    double const a = dir_perp_x * dir_perp_x + dir_perp_y * dir_perp_y + dir_perp_z * dir_perp_z;

    if (std::abs(a) < MIN_DENOM) {
      return;
    }

    double const b = 2.0 * (rc_perp_x * dir_perp_x + rc_perp_y * dir_perp_y + rc_perp_z * dir_perp_z);
    double const r_sq = cylinder.r * cylinder.r;
    double const c = rc_perp_x * rc_perp_x + rc_perp_y * rc_perp_y + rc_perp_z * rc_perp_z - r_sq;

    double const discriminante = b * b - 4.0 * a * c;

    if (discriminante < 0.0) {
      return;
    }

    // Optimización: calcular valores comunes una sola vez
    double const sqrt_disc = std::sqrt(discriminante);
    double const inv_2a = 1.0 / (2.0 * a);
    double const lambda1 = (-b - sqrt_disc) * inv_2a;
    double const lambda2 = (-b + sqrt_disc) * inv_2a;

    // Probar la intersección más cercana primero
    for (double const lambda : {lambda1, lambda2}) {
      if (lambda > MIN_DISTANCE) {
        // Calcular intersección inline
        double const int_x = ray_origin.x + ray.direction.x * lambda;
        double const int_y = ray_origin.y + ray.direction.y * lambda;
        double const int_z = ray_origin.z + ray.direction.z * lambda;
        render::vector const intersec{int_x, int_y, int_z};

        if (intersection_valid(intersec, cylinder, axis_norm, half_height)) {
          // Calcular normal perpendicular inline
          double const vec_x = int_x - cylinder.coordinates.x;
          double const vec_y = int_y - cylinder.coordinates.y;
          double const vec_z = int_z - cylinder.coordinates.z;

          double const dot_axis = vec_x * axis_norm.x + vec_y * axis_norm.y + vec_z * axis_norm.z;
          double const perp_x = vec_x - axis_norm.x * dot_axis;
          double const perp_y = vec_y - axis_norm.y * dot_axis;
          double const perp_z = vec_z - axis_norm.z * dot_axis;

          // Normalizar
          double const mag = std::sqrt(perp_x * perp_x + perp_y * perp_y + perp_z * perp_z);
          double const inv_mag = 1.0 / mag;

          render::vector const normal{perp_x * inv_mag, perp_y * inv_mag, perp_z * inv_mag};
          render::assign_ray(ray, lambda, normal, cylinder.material);
          break;
        }
      }
    }
  }

  void cylinder_bases(objects::cylinder const & cylinder, render::ray & ray,
                      render::vector const & ray_origin, render::vector const & axis_norm,
                      double const half_height) {

    // Optimización: precalcular posiciones de las bases
    double const upper_x = cylinder.coordinates.x + axis_norm.x * half_height;
    double const upper_y = cylinder.coordinates.y + axis_norm.y * half_height;
    double const upper_z = cylinder.coordinates.z + axis_norm.z * half_height;

    double const lower_x = cylinder.coordinates.x - axis_norm.x * half_height;
    double const lower_y = cylinder.coordinates.y - axis_norm.y * half_height;
    double const lower_z = cylinder.coordinates.z - axis_norm.z * half_height;

    double const r_sq = cylinder.r * cylinder.r;

    // Base superior
    double const upper_den = ray.direction.x * axis_norm.x +
                            ray.direction.y * axis_norm.y +
                            ray.direction.z * axis_norm.z;

    if (std::abs(upper_den) > MIN_DENOM) {
      double const to_upper_x = upper_x - ray_origin.x;
      double const to_upper_y = upper_y - ray_origin.y;
      double const to_upper_z = upper_z - ray_origin.z;

      double const to_upper_dot = to_upper_x * axis_norm.x +
                                  to_upper_y * axis_norm.y +
                                  to_upper_z * axis_norm.z;

      double const lambda_upper = to_upper_dot / upper_den;

      if (lambda_upper > MIN_DISTANCE) {
        double const int_x = ray_origin.x + ray.direction.x * lambda_upper;
        double const int_y = ray_origin.y + ray.direction.y * lambda_upper;
        double const int_z = ray_origin.z + ray.direction.z * lambda_upper;

        double const diff_x = int_x - upper_x;
        double const diff_y = int_y - upper_y;
        double const diff_z = int_z - upper_z;

        double const dist_sq = diff_x * diff_x + diff_y * diff_y + diff_z * diff_z;

        if (dist_sq <= r_sq) {
          render::assign_ray(ray, lambda_upper, axis_norm, cylinder.material);
        }
      }
    }

    // Base inferior
    render::vector const axis_norm_inv{-axis_norm.x, -axis_norm.y, -axis_norm.z};

    double const lower_den = ray.direction.x * axis_norm_inv.x +
                            ray.direction.y * axis_norm_inv.y +
                            ray.direction.z * axis_norm_inv.z;

    if (std::abs(lower_den) > MIN_DENOM) {
      double const to_lower_x = lower_x - ray_origin.x;
      double const to_lower_y = lower_y - ray_origin.y;
      double const to_lower_z = lower_z - ray_origin.z;

      double const to_lower_dot = to_lower_x * axis_norm_inv.x +
                                  to_lower_y * axis_norm_inv.y +
                                  to_lower_z * axis_norm_inv.z;

      double const lambda_lower = to_lower_dot / lower_den;

      if (lambda_lower > MIN_DISTANCE) {
        double const int_x = ray_origin.x + ray.direction.x * lambda_lower;
        double const int_y = ray_origin.y + ray.direction.y * lambda_lower;
        double const int_z = ray_origin.z + ray.direction.z * lambda_lower;

        double const diff_x = int_x - lower_x;
        double const diff_y = int_y - lower_y;
        double const diff_z = int_z - lower_z;

        double const dist_sq = diff_x * diff_x + diff_y * diff_y + diff_z * diff_z;

        if (dist_sq <= r_sq) {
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
      // Optimización: precalcular valores que se usan múltiples veces
      double const height = cyl.direction.magnitude();
      double const inv_height = 1.0 / height;
      render::vector const axis_norm{
        cyl.direction.x * inv_height,
        cyl.direction.y * inv_height,
        cyl.direction.z * inv_height
      };
      double const half_height = height * 0.5;

      cylinder_curve(cyl, ray, ray_origin, axis_norm, half_height);
      cylinder_bases(cyl, ray, ray_origin, axis_norm, half_height);
    }
  }
}