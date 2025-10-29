#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <format>
#include <gsl/gsl>
#include <iostream>
#include <random>
#include <vector>

#include "config.hpp"
#include "cylinder.hpp"
#include "logging.hpp"
#include "pov.hpp"
#include "ray.hpp"
#include "ray_trace.hpp"
#include "scenario.hpp"
#include "shape.hpp"
#include "sphere.hpp"
#include "vector.hpp"

// TODO: Cuando se crea el rayo que se cree con un valor de distancia alta para comparaciones(o
// ponerle un constructor por default)

namespace {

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
    // Clamp dir_y al rango [-1, 1]
    dir_y = std::clamp(dir_y, -1.0, 1.0);

    // Normalizar el vector a la posicion del array
    auto const y_grad = static_cast<size_t>((dir_y + 1.0) * render::GRAD_NORM_VAL);

    return background_gradient.at(y_grad);
  }

  // Función para juntar todas las intersecciones
  void intersections(std::vector<objects::cylinder> const & cylinders,
                     std::vector<objects::sphere> const & spheres, render::ray & ray,
                     render::vector const & pixel_pos) {
    objects::cylinder::cylinder_intersections(cylinders, ray, pixel_pos);
    objects::sphere::sphere_intersect(spheres, ray, pixel_pos);
  }

  void reflexion_metal(render::ray & ray, parse::config cfg, parse::material mat) {
    double const diffussion = mat.parameters[3];  // El cuarto parametro del metal es la difusión
    std::mt19937 const gen(cfg.material_rng_seed);
    std::uniform_real_distribution<double> distrib(-diffussion,
                                                   diffussion);  // Generación del número aleatorio
    render::vector const diffussion_vec{distrib(gen), distrib(gen), distrib(gen)};
    render::vector const norm      = ray.normal;
    render::vector const aux_vec   = norm.scalar_multiply(ray.direction.scalar_product(norm));
    render::vector const init_refr = ray.direction - aux_vec.scalar_multiply(2);
    ray.direction                  = init_refr.normalize() + diffussion_vec;
  }

  void reflexion_mate(render::ray & ray, parse::config cfg) {
    std::mt19937 gen(cfg.material_rng_seed);
    std::uniform_real_distribution<double> distrib(-1.0, 1.0);  // Generación del número aleatorio
    render::vector norm = ray.normal;
    norm.x += distrib(gen);
    norm.y += distrib(gen);
    norm.z += distrib(gen);
    double const comp_val = std::pow(10, -8);
    if (norm.x > comp_val and norm.y > comp_val and norm.z > comp_val) {
      ray.direction = norm;
    } else {
      ray.direction = ray.normal;
    }
  }

  void reflexion_refractivo(render::ray rayo, parse::material material) {
    double refr             = material.parameters[0];
    render::vector unit_dir = rayo.direction.normalize();
    double cos              = std::min(unit_dir.invert().scalar_product(rayo.normal), 1.0);
    double sin              = std::sqrt(1 - std::pow(cos, 2));
    double refr_correct     = (rayo.outwards) ? refr : 1 / refr;
    if (refr_correct * sin > 1) {
      render::vector aux = rayo.normal.scalar_multiply(unit_dir.scalar_product(rayo.normal));
      rayo.direction     = unit_dir - aux;
    } else {
      render::vector u =
          (unit_dir + rayo.normal.scalar_multiply(cos)).scalar_multiply(refr_correct);
      render::vector v =
          rayo.normal.scalar_multiply(std::sqrt(std::abs(1 - std::pow(u.magnitude(), 2)))).invert();
      rayo.direction = u + v;
    }
  }

}  // namespace

namespace render {

  void calculate_colors(pov const & pov, parse::config const & cfg,
                        parse::scene_context const & scene) {
    // Precalcular valores de la gradiente
    std::array<vector, GRAD_NORM_VAL * 2 + 1> background_gradient{};
    precalculate_background_gradient(cfg, background_gradient);

    util::log(std::cout, std::format("Tamaño imagen (w x h): {} x {}", pov.tamanio_imagen[0],
                                     pov.tamanio_imagen[1]));
    util::log(std::cout, std::format("Posición cámara: ({}, {}, {})", pov.posicion.x,
                                     pov.posicion.y, pov.posicion.z));
    util::log(std::cout, std::format("Origen ventana: ({}, {}, {})", pov.origen.x, pov.origen.y,
                                     pov.origen.z));

    vector const delta_x = pov.vector_ph.scalar_division(pov.tamanio_imagen[0]);
    vector const delta_y = pov.vector_pv.scalar_division(pov.tamanio_imagen[1]);

    util::log(std::cout, std::format("Delta_x mag: {}", delta_x.magnitude()));
    util::log(std::cout, std::format("Delta_y mag: {}", delta_y.magnitude()));

    for (int fila = 0; fila < pov.tamanio_imagen[1]; ++fila) {
      for (int col = 0; col < pov.tamanio_imagen[0]; ++col) {
        for (int n_ray = 0; n_ray < cfg.samples_per_pixel; ++n_ray) {
          std::mt19937_64 gen(pov.semilla);
          std::uniform_real_distribution<double> distrib(-0.5, 0.5);
          double const random_x  = distrib(gen);  // Generación del número aleatorio
          double const random_y  = distrib(gen);
          vector const pixel_pos = pov.origen +
                                   delta_x.scalar_multiply(col + random_x) +
                                   delta_y.scalar_multiply(fila + random_y);

          vector const ray_dir_unnorm = pixel_pos - pov.posicion;
          vector const ray_dir        = ray_dir_unnorm.normalize();

          ray ray(pixel_pos, ray_dir, false, std::pow(10, 8), cfg.max_depth, background_gradient);
          intersections(scene.cylinders, scene.spheres, ray, pixel_pos);
        }
        vector const base_color = get_background_color(ray_dir.y, background_gradient);
        save_color(base_color.x, base_color.y, base_color.z, 1.0 / cfg.gamma);
      }
    }
  }

}  // namespace render
