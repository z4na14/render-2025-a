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

  [[nodiscard]] render::vector random_in_unit_sphere(std::mt19937_64 & gen) {
    std::uniform_real_distribution distrib(-1.0, 1.0);
    while (true) {
      render::vector p{distrib(gen), distrib(gen), distrib(gen)};
      // p.scalar_product(p) es la magnitud al cuadrado
      if (p.scalar_product(p) >= 1.0) {
        continue;  // Si está fuera de la esfera, reintenta
      }
      return p;
    }
  }

  void precalculate_background_gradient(
      parse::config const & cfg,
      std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> & background_gradient) {
    constexpr size_t iter_max_val = static_cast<size_t>(render::GRAD_NORM_VAL) * 2 + 1;
    for (size_t i = 0; i < iter_max_val; ++i) {
      double const d_y          = gsl::narrow_cast<double>(i) / render::GRAD_NORM_VAL - 1.0;
      double const m            = (d_y + 1.0) / 2.0;
      background_gradient.at(i) = cfg.background_light_color.scalar_multiply(1.0 - m) +
                                  cfg.background_dark_color.scalar_multiply(m);
    }
  }

  [[nodiscard]] render::vector get_background_color(
      double dir_y,
      std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const & background_gradient) {
    dir_y             = std::clamp(dir_y, -1.0, 1.0);
    auto const y_grad = static_cast<size_t>((dir_y + 1.0) * render::GRAD_NORM_VAL);
    return background_gradient.at(y_grad);
  }

  void intersections(std::vector<objects::cylinder> const & cylinders,
                     std::vector<objects::sphere> const & spheres, render::ray & ray,
                     render::vector const & ray_origin) {
    objects::sphere::sphere_intersect(spheres, ray, ray_origin);
    objects::cylinder::cylinder_intersections(cylinders, ray, ray_origin);
  }

  // Función sobrecargada para reflejos sobre materiales metálicos
  render::vector get_reflectance(render::ray & ray, parse::material const & mat, std::mt19937_64 & gen) {
    double const diffussion = mat.parameters[3];
    std::uniform_real_distribution distrib(-diffussion, diffussion);
    render::vector const diffussion_vec{distrib(gen), distrib(gen), distrib(gen)};
    render::vector const norm      = ray.normal;
    render::vector const aux_vec   = norm.scalar_multiply(ray.direction.scalar_product(norm));
    render::vector const init_refr = ray.direction - aux_vec.scalar_multiply(2.0);
    ray.direction                  = init_refr.normalize() + diffussion_vec;

    return render::vector{ray.material.parameters[0], ray.material.parameters[1],
                                   ray.material.parameters[2]};
  }

  // Función sobrecargada para materiales mate
  render::vector get_reflectance(render::ray & ray, std::mt19937_64 & gen) {
    render::vector const scatter_direction = ray.normal + random_in_unit_sphere(gen);

    if (constexpr double comp_val = 1e-8; std::abs(scatter_direction.x) < comp_val and
                                          std::abs(scatter_direction.y) < comp_val and
                                          std::abs(scatter_direction.z) < comp_val)
    {
      ray.direction = ray.normal;
    } else {
      ray.direction = scatter_direction.normalize();
    }

    return render::vector{ray.material.parameters[0], ray.material.parameters[1],
                                   ray.material.parameters[2]};
  }

  bool get_reflectance(render::ray & rayo, parse::material const & material) {
    double const refr             = material.parameters[0];
    render::vector const unit_dir = rayo.direction.normalize();
    double const cos_theta        = std::min(unit_dir.invert().scalar_product(rayo.normal), 1.0);
    double const sin_theta        = std::sqrt(1.0 - cos_theta * cos_theta);
    double const refr_correct     = (rayo.outwards) ? (1.0 / refr) : refr;
    if (refr_correct * sin_theta > 1.0) {
      render::vector const aux = rayo.normal.scalar_multiply(unit_dir.scalar_product(rayo.normal));
      rayo.direction           = unit_dir - aux.scalar_multiply(2.0);

      return false;
    }

    render::vector const u =
        (unit_dir + rayo.normal.scalar_multiply(cos_theta)).scalar_multiply(refr_correct);
    render::vector const v =
        rayo.normal.scalar_multiply(-std::sqrt(std::abs(1.0 - u.magnitude() * u.magnitude())));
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

    // Actualizar origen al punto de intersección DESPUÉS de calcular intersecciones
    render::vector const new_origin = ray.at(ray.distance);
    render::vector reflectance;
    bool did_refract = false;  // Flag para saber si se refractó

    if (ray.material.type == "matte") {
      reflectance = get_reflectance(ray, gen);
    } else if (ray.material.type == "metal") {
      reflectance = get_reflectance(ray, ray.material, gen);
    } else if (ray.material.type == "refractive") {
      did_refract = get_reflectance(ray, ray.material);  // Captura si refractó o reflejó (TIR)
      reflectance = render::vector{1.0, 1.0, 1.0};
    }

    // Determinar el offset basado en el tipo de interacción
    if (ray.material.type == "refractive" and did_refract) {
      // Refracción: el rayo cambia de medio
      if (ray.outwards) {
        // Rayo entrando al material → offset hacia adentro
        ray.origin = new_origin - ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      } else {
        // Rayo saliendo del material → offset hacia afuera
        ray.origin = new_origin + ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      }
    } else {
      // Reflexión (mate, metal, o TIR en refractivo): el rayo permanece en el mismo medio
      if (ray.outwards) {
        // Rayo vino de fuera → continúa fuera
        ray.origin = new_origin + ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      } else {
        // Rayo vino de dentro → continúa dentro
        ray.origin = new_origin - ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
      }
    }

    ray.intersection = false;
    ray.distance     = 1e8;

    // Llamada recursiva
    render::vector const reflected_color = calculate_colors(scene, ray, gen);

    // Atenuación con reflectancia
    return reflected_color * reflectance;
  }

}  // namespace

namespace render {

  void ray_trace(pov const & pov, parse::config const & cfg, parse::scene_context const & scene) {
    std::array<vector, GRAD_NORM_VAL * 2 + 1> background_gradient{};
    precalculate_background_gradient(cfg, background_gradient);

    vector const delta_x = pov.vector_ph.scalar_division(pov.tamanio_imagen[0]);
    vector const delta_y = pov.vector_pv.scalar_division(pov.tamanio_imagen[1]);

    std::mt19937_64 gen_pixel(pov.semilla);
    std::mt19937_64 gen_material(cfg.material_rng_seed);
    std::uniform_real_distribution<double> distrib(-0.5, 0.5);

    for (int fila = 0; fila < pov.tamanio_imagen[1]; ++fila) {
      for (int col = 0; col < pov.tamanio_imagen[0]; ++col) {
        vector color_sum{0.0, 0.0, 0.0};

        for (int n_ray = 0; n_ray < cfg.samples_per_pixel; ++n_ray) {
          vector const pixel_pos = pov.origen +
                                   delta_x.scalar_multiply(col + distrib(gen_pixel)) +
                                   delta_y.scalar_multiply(fila + distrib(gen_pixel));

          vector const ray_dir_unnorm = pixel_pos - pov.posicion;
          vector const ray_dir        = ray_dir_unnorm.normalize();

          ray ray_obj(pov.posicion, ray_dir, false, 1e8, cfg.max_depth, background_gradient);

          color_sum = color_sum + calculate_colors(scene, ray_obj, gen_material);
        }

        vector const base_color = color_sum.scalar_division(cfg.samples_per_pixel);
        save_color(base_color.x, base_color.y, base_color.z, 1.0 / cfg.gamma);
      }
    }
  }

}  // namespace render
