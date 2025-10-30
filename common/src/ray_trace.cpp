#include <algorithm>
#include <array>
#include <cmath>
#include <format>
#include <gsl/gsl>
#include <random>
#include <vector>

#include "config.hpp"
#include "cylinder.hpp"
#include "pov.hpp"
#include "ray.hpp"
#include "ray_trace.hpp"
#include "scenario.hpp"
#include "shape.hpp"
#include "sphere.hpp"
#include "vector.hpp"

namespace {

  // Optimización: inline para funciones pequeñas y frecuentes
  [[nodiscard]] inline render::vector random_in_unit_sphere(std::mt19937_64 & gen) {
    std::uniform_real_distribution<double> distrib(-1.0, 1.0);
    // Optimización: usar magnitud cuadrada para evitar sqrt
    while (true) {
      render::vector const p{distrib(gen), distrib(gen), distrib(gen)};
      double const mag_sq = p.scalar_product(p);
      if (mag_sq < 1.0) {
        return p;
      }
    }
  }

  void precalculate_background_gradient(
      parse::config const & cfg,
      std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> & background_gradient) {
    constexpr size_t iter_max_val = static_cast<size_t>(render::GRAD_NORM_VAL) * 2 + 1;

    // Optimización: precalcular los vectores de color
    render::vector const light = cfg.background_light_color;
    render::vector const dark = cfg.background_dark_color;

    for (size_t i = 0; i < iter_max_val; ++i) {
      double const d_y = gsl::narrow_cast<double>(i) / render::GRAD_NORM_VAL - 1.0;
      double const m = (d_y + 1.0) * 0.5;
      double const one_minus_m = 1.0 - m;

      // Optimización: operación vectorial inline
      background_gradient[i] = render::vector{
        light.x * one_minus_m + dark.x * m,
        light.y * one_minus_m + dark.y * m,
        light.z * one_minus_m + dark.z * m
      };
    }
  }

  [[nodiscard]] inline render::vector get_background_color(
      double dir_y,
      std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const & background_gradient) {
    // Optimización: clamp manual es más rápido
    if (dir_y < -1.0) dir_y = -1.0;
    if (dir_y > 1.0) dir_y = 1.0;

    auto const y_grad = static_cast<size_t>((dir_y + 1.0) * render::GRAD_NORM_VAL);
    return background_gradient[y_grad];
  }

  // Optimización: inline para reducir overhead de llamadas
  inline void intersections(std::vector<objects::cylinder> const & cylinders,
                     std::vector<objects::sphere> const & spheres, render::ray & ray,
                     render::vector const & ray_origin) {
    objects::sphere::sphere_intersect(spheres, ray, ray_origin);
    objects::cylinder::cylinder_intersections(cylinders, ray, ray_origin);
  }

  inline void reflexion_metal(render::ray & ray, parse::material const & mat, std::mt19937_64 & gen) {
    double const diffussion = mat.parameters[3];
    std::uniform_real_distribution distrib(-diffussion, diffussion);

    render::vector const diffussion_vec{distrib(gen), distrib(gen), distrib(gen)};
    render::vector const norm = ray.normal;

    // Optimización: calcular dot product una vez
    double const dot = ray.direction.scalar_product(norm);
    render::vector const aux_vec = norm.scalar_multiply(dot);
    render::vector const init_refr = ray.direction - aux_vec.scalar_multiply(2.0);

    ray.direction = init_refr.normalize() + diffussion_vec;
  }

  inline void reflexion_mate(render::ray & ray, std::mt19937_64 & gen) {
    render::vector const scatter_direction = ray.normal + random_in_unit_sphere(gen);

    // Optimización: constexpr para constantes
    constexpr double comp_val = 1e-8;

    // Optimización: comparar magnitud cuadrada es más rápido
    double const mag_sq = scatter_direction.scalar_product(scatter_direction);

    if (mag_sq < comp_val * comp_val) {
      ray.direction = ray.normal;
    } else {
      // Optimización: normalizar usando magnitud cuadrada ya calculada
      double const inv_mag = 1.0 / std::sqrt(mag_sq);
      ray.direction = render::vector{
        scatter_direction.x * inv_mag,
        scatter_direction.y * inv_mag,
        scatter_direction.z * inv_mag
      };
    }
  }

  bool reflexion_refractivo(render::ray & rayo, parse::material const & material) {
    double const refr = material.parameters[0];

    // Optimización: usar magnitud cuadrada para normalizar
    double const dir_mag_sq = rayo.direction.scalar_product(rayo.direction);
    double const inv_dir_mag = 1.0 / std::sqrt(dir_mag_sq);
    render::vector const unit_dir{
      rayo.direction.x * inv_dir_mag,
      rayo.direction.y * inv_dir_mag,
      rayo.direction.z * inv_dir_mag
    };

    double const dot_product = -unit_dir.scalar_product(rayo.normal);
    double const cos_theta = std::min(dot_product, 1.0);
    double const sin_theta_sq = 1.0 - cos_theta * cos_theta;
    double const refr_correct = rayo.outwards ? (1.0 / refr) : refr;

    // Optimización: comparar cuadrados
    if (refr_correct * refr_correct * sin_theta_sq > 1.0) {
      // Reflexión total interna
      double const dot = unit_dir.scalar_product(rayo.normal);
      render::vector const aux = rayo.normal.scalar_multiply(dot);
      rayo.direction = unit_dir - aux.scalar_multiply(2.0);
      return false;
    }

    // Refracción
    render::vector const u = (unit_dir + rayo.normal.scalar_multiply(cos_theta)).scalar_multiply(refr_correct);
    double const u_mag_sq = u.scalar_product(u);
    double const v_factor = -std::sqrt(std::abs(1.0 - u_mag_sq));
    render::vector const v = rayo.normal.scalar_multiply(v_factor);

    rayo.direction = u + v;
    return true;
  }

  render::vector calculate_colors(parse::scene_context const & scene, render::ray & ray,
                                  std::mt19937_64 & gen) {
    // Caso base: profundidad agotada
    if (ray.depth <= 0) {
      return render::vector{0.0, 0.0, 0.0};
    }

    // Calcular intersecciones desde el origen actual del rayo
    intersections(scene.cylinders, scene.spheres, ray, ray.origin);

    // Si no hay intersección, devolver color de fondo
    if (!ray.intersection) {
      return get_background_color(ray.direction.y, ray.background);
    }

    // Hay intersección: preparar para siguiente rebote
    ray.depth -= 1;

    // Calcular punto de intersección
    render::vector const new_origin = ray.at(ray.distance);

    render::vector reflectance{1.0, 1.0, 1.0};
    bool did_refract = false;

    // Optimización: usar referencias para evitar copias
    auto const & mat_type = ray.material.type;
    auto const & mat_params = ray.material.parameters;

    if (mat_type == "matte") {
      reflexion_mate(ray, gen);
      reflectance = render::vector{mat_params[0], mat_params[1], mat_params[2]};
    } else if (mat_type == "metal") {
      reflexion_metal(ray, ray.material, gen);
      reflectance = render::vector{mat_params[0], mat_params[1], mat_params[2]};
    } else if (mat_type == "refractive") {
      did_refract = reflexion_refractivo(ray, ray.material);
      // Reflectance ya es (1,1,1)
    }

    // *** CORRECCIÓN CRÍTICA: Lógica correcta del offset ***
    if (mat_type == "refractive" && did_refract) {
      // Refracción: el rayo cambia de medio
      if (ray.outwards) {
        // Rayo entrando al material → offset hacia adentro
        ray.origin = new_origin - ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      } else {
        // Rayo saliendo del material → offset hacia afuera
        ray.origin = new_origin + ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      }
    } else {
      // Reflexión (mate, metal, o TIR): el rayo permanece en el mismo medio
      if (ray.outwards) {
        // Rayo vino de fuera → continúa fuera
        ray.origin = new_origin + ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      } else {
        // Rayo vino de dentro → continúa dentro
        ray.origin = new_origin - ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      }
    }

    ray.intersection = false;
    ray.distance = 1e8;

    // Llamada recursiva
    render::vector const reflected_color = calculate_colors(scene, ray, gen);

    // Optimización: multiplicación componente a componente inline
    return render::vector{
      reflected_color.x * reflectance.x,
      reflected_color.y * reflectance.y,
      reflected_color.z * reflectance.z
    };
  }

}

namespace render {

  void ray_trace(pov const & pov, parse::config const & cfg, parse::scene_context const & scene) {
    std::array<vector, GRAD_NORM_VAL * 2 + 1> background_gradient{};
    precalculate_background_gradient(cfg, background_gradient);

    // Optimización: precalcular valores constantes
    vector const delta_x = pov.vector_ph.scalar_division(pov.tamanio_imagen[0]);
    vector const delta_y = pov.vector_pv.scalar_division(pov.tamanio_imagen[1]);

    int const width = pov.tamanio_imagen[0];
    int const height = pov.tamanio_imagen[1];
    int const samples = cfg.samples_per_pixel;
    double const inv_samples = 1.0 / static_cast<double>(samples);
    double const inv_gamma = 1.0 / cfg.gamma;

    std::mt19937_64 gen_pixel(pov.semilla);
    std::mt19937_64 gen_material(cfg.material_rng_seed);
    std::uniform_real_distribution distrib(-0.5, 0.5);
    ray ray_obj{vector{0,0,0}, vector{0,0,0}, false, 0, 0, background_gradient};

    for (int fila = 0; fila < height; ++fila) {
      // Optimización: precalcular parte constante de fila
      vector const row_offset = delta_y.scalar_multiply(fila);

      for (int col = 0; col < width; ++col) {
        vector color_sum{0.0, 0.0, 0.0};

        // Optimización: precalcular posición base del pixel
        vector const col_offset = delta_x.scalar_multiply(col);
        vector const pixel_base = pov.origen + col_offset + row_offset;

        for (int n_ray = 0; n_ray < samples; ++n_ray) {
          double const rand_x = distrib(gen_pixel);
          double const rand_y = distrib(gen_pixel);

          vector const pixel_pos{
            pixel_base.x + delta_x.x * rand_x + delta_y.x * rand_y,
            pixel_base.y + delta_x.y * rand_x + delta_y.y * rand_y,
            pixel_base.z + delta_x.z * rand_x + delta_y.z * rand_y
          };

          vector const ray_dir_unnorm = pixel_pos - pov.posicion;

          // Normalizar inline
          double const mag_sq = ray_dir_unnorm.scalar_product(ray_dir_unnorm);
          double const inv_mag = 1.0 / std::sqrt(mag_sq);
          vector const ray_dir{
            ray_dir_unnorm.x * inv_mag,
            ray_dir_unnorm.y * inv_mag,
            ray_dir_unnorm.z * inv_mag
          };

          // Modificar el mismo objeto con las nuevas variables
          ray_obj.origin       = pov.posicion;
          ray_obj.direction    = ray_dir;
          ray_obj.intersection = false;
          ray_obj.distance     = 1e8;
          ray_obj.depth        = cfg.max_depth;

          vector const sample_color = calculate_colors(scene, ray_obj, gen_material);

          color_sum.x += sample_color.x;
          color_sum.y += sample_color.y;
          color_sum.z += sample_color.z;
        }

        double const avg_r = color_sum.x * inv_samples;
        double const avg_g = color_sum.y * inv_samples;
        double const avg_b = color_sum.z * inv_samples;

        save_color(avg_r, avg_g, avg_b, inv_gamma);
      }
    }
  }

}