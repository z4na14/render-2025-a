#include <cmath>
#include <gsl/gsl>
#include <random>
#include <array>
#include <vector>
#include <algorithm>
#include <cstddef>

#include "ray_trace.hpp"
#include "scenario.hpp"
#include "config.hpp"
#include "cylinder.hpp"
#include "ray.hpp"
#include "shape.hpp"
#include "sphere.hpp"
#include "vector.hpp"
#include "pov.hpp"


namespace {

    // Genera un vector con dirección unitaria aleatoria
    [[nodiscard]] render::vector unidad_aleatoria(std::mt19937_64 & gen) {
        std::uniform_real_distribution distrib(-1.0, 1.0);
        return {distrib(gen), distrib(gen), distrib(gen)};
    }

    // Precalculación del gradiente en un hilo con todos los valores accesibles en orden
    void precalcular_gradiente(parse::config const & cfg,
            std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> & gradiente_vec) {
        constexpr size_t iter_max_val = static_cast<size_t>(render::GRAD_NORM_VAL) * 2 + 1;

        render::vector const light = cfg.background_light_color;
        render::vector const dark    = cfg.background_dark_color;

        for (size_t i = 0; i < iter_max_val; ++i) {
            double const d_y                   = gsl::narrow_cast<double>(i) / render::GRAD_NORM_VAL - 1.0;
            double const m                       = (d_y + 1.0) * 0.5;
            double const one_minus_m = 1.0 - m;

            gradiente_vec.at(i) =
                    render::vector{light.x * one_minus_m + dark.x * m, light.y * one_minus_m + dark.y * m,
                                                   light.z * one_minus_m + dark.z * m};
        }
    }

    // Cálculo del indice dentro del gradiente del fondo
    [[nodiscard]] render::vector valor_fondo(
            double const dir_y,
            std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const & gradiente_vec) {
        // Normalizamos a un valor positivo, y al tamaño del array
        auto const y_grad = static_cast<size_t>((dir_y + 1.0) * render::GRAD_NORM_VAL);

        // Y devolvemos el valor del fondo
        return gradiente_vec.at(y_grad);
    }

    // Comprobamos si el rayo actual intersecta con alguno de los cilindros o las esferas.
    void interseccion(std::vector<objects::cylinder> const & cilindros,
                                        std::vector<objects::sphere> const & esferas, render::ray & rayo,
                                        render::vector const & origen_rayo) {
        objects::sphere::sphere_intersect(esferas, rayo, origen_rayo);
        objects::cylinder::cylinder_intersections(cilindros, rayo, origen_rayo);
    }

    void reflexion_metal(render::ray & ray, parse::material const & mat, std::mt19937_64 & gen) {
        double const diffussion = mat.parameters[3];
        std::uniform_real_distribution distrib(-diffussion, diffussion);

        render::vector const diffussion_vec{distrib(gen), distrib(gen), distrib(gen)};
        render::vector const norm = ray.normal;

        double const dot                               = ray.direction.scalar_product(norm);
        render::vector const aux_vec       = norm.scalar_multiply(dot);
        render::vector const init_refr = ray.direction - aux_vec.scalar_multiply(2.0);

        ray.direction = (init_refr.normalize() + diffussion_vec).normalize();
    }

    void reflexion_mate(render::ray & ray, std::mt19937_64 & gen) {
        render::vector const scatter_direction = ray.normal + unidad_aleatoria(gen);

        if (scatter_direction.scalar_product(scatter_direction) < MIN_DISTANCE * MIN_DISTANCE) {
            ray.direction = ray.normal;    // Usar la normal si el vector es nulo
        } else {
            // Normalizar el vector de dispersión
            ray.direction = scatter_direction.normalize();
        }
    }

  bool reflexion_refractivo(render::ray & rayo, parse::material const & material) {
      double const refr = material.parameters[0];

      double const dir_mag_sq    = rayo.direction.scalar_product(rayo.direction);
      double const inv_dir_mag = 1.0 / std::sqrt(dir_mag_sq);
      render::vector const unit_dir{rayo.direction.x * inv_dir_mag, rayo.direction.y * inv_dir_mag,
                                                                  rayo.direction.z * inv_dir_mag};

      double const dot_product    = -unit_dir.scalar_product(rayo.normal);
      double const cos_theta      = std::min(dot_product, 1.0);
      double const sin_theta_sq   = 1.0 - cos_theta * cos_theta;
      double const refr_correct   = rayo.outwards ? (1.0 / refr) : refr;

      if (refr_correct * refr_correct * sin_theta_sq > 1.0) {
          // Reflexión total interna
          double const dot                   = unit_dir.scalar_product(rayo.normal);
          render::vector const aux = rayo.normal.scalar_multiply(dot);
          rayo.direction                       = (unit_dir - aux.scalar_multiply(2.0)).normalize();
          return false;
      }

      // Refracción
      render::vector const u =
              (unit_dir + rayo.normal.scalar_multiply(cos_theta)).scalar_multiply(refr_correct);
      double const u_mag_sq    = u.scalar_product(u);
      double const v_factor    = -std::sqrt(std::abs(1.0 - u_mag_sq));
      render::vector const v = rayo.normal.scalar_multiply(v_factor);

      rayo.direction = (u + v).normalize();
      return true;
  }

  void set_origin(render::ray & ray, std::mt19937_64 & gen, render::vector & reflectance) {
      bool did_refract                                = false;
      render::vector const new_origin = ray.at(ray.distance);
      if (ray.material.type == "matte") {
          reflexion_mate(ray, gen);
          reflectance = render::vector{ray.material.parameters[0], ray.material.parameters[1],
                                                                     ray.material.parameters[2]};

      } else if (ray.material.type == "metal") {
          reflexion_metal(ray, ray.material, gen);
          reflectance = render::vector{ray.material.parameters[0], ray.material.parameters[1],
                                                                     ray.material.parameters[2]};
      } else if (ray.material.type == "refractive") {
          did_refract = reflexion_refractivo(ray, ray.material);
          // Reflectance ya es (1,1,1) por defecto
      }
      if (ray.material.type == "refractive" and did_refract) {
          // Refracción: el rayo cambia de medio
          if (ray.outwards) {
              // Rayo entrando al material -> offset hacia adentro
              ray.origin = new_origin - ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
          } else {
              // Rayo saliendo del material -> offset hacia afuera
              ray.origin = new_origin + ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
          }
      } else {
          // Reflexión (mate, metal, o TIR): el rayo permanece en el mismo medio
          if (ray.outwards) {
              // Rayo vino de fuera -> continúa fuera
              ray.origin = new_origin + ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
          } else {
              // Rayo vino de dentro -> continúa dentro
              ray.origin = new_origin - ray.geometric_normal.scalar_multiply(MIN_DISTANCE);
          }
      }
  }

  render::vector calculate_colors(parse::scene_context const & scene,
    render::ray const & ray, std::mt19937_64 & gen, int const max_depth) {

      render::vector path_throughput{1.0, 1.0, 1.0}; // Color acumulado por multiplicaciones
      render::ray current_ray = ray;    // Usar una copia local para iterar

      for (int depth = 0; depth < max_depth; ++depth) {
          // Resetear el rayo para la nueva iteración
          current_ray.distance           = render::DISTANCIA;
          current_ray.intersection = false;

          // Calcular intersecciones desde el origen actual del rayo
          interseccion(scene.cylinders, scene.spheres, current_ray, current_ray.origin);

          if (!current_ray.intersection) {
              // No hay intersección, devolver color de fondo multiplicado por el 'throughput'
              render::vector const background_color =
                      valor_fondo(current_ray.direction.y, current_ray.background);
              return render::vector{path_throughput.x * background_color.x,
                                                             path_throughput.y * background_color.y,
                                                             path_throughput.z * background_color.z};
          }

          // Hay intersección. Calcular reflectancia y preparar el siguiente rayo.
          render::vector reflectance{1.0, 1.0, 1.0};    // Default para refractivo

          // set_origin actualiza current_ray.origin y current_ray.direction
          set_origin(current_ray, gen, reflectance);

          // Acumular 'throughput' (atenuación de color)
          path_throughput.x *= reflectance.x;
          path_throughput.y *= reflectance.y;
          path_throughput.z *= reflectance.z;
      }

      // Si se alcanza max_depth, la luz se considera absorbida (negro)
      return render::vector{0.0, 0.0, 0.0};
  }

    void change_ray(render::ray & ray_obj, render::pov const & pov,
                                    render::vector const & pixel_pos) {
        render::vector const ray_dir_unnorm = pixel_pos - pov.posicion;

        double const mag_sq    = ray_dir_unnorm.scalar_product(ray_dir_unnorm);
        double const inv_mag = 1.0 / std::sqrt(mag_sq);
        render::vector const ray_dir{ray_dir_unnorm.x * inv_mag, ray_dir_unnorm.y * inv_mag,
                                                                   ray_dir_unnorm.z * inv_mag};

        // Modificar el mismo objeto con las nuevas variables
        ray_obj.origin       = pov.posicion;
        ray_obj.direction    = ray_dir;
        ray_obj.intersection = false;
        ray_obj.distance     = 1e8;
    }

    void sum_color(render::vector & color_sum, render::vector const & sample_color) {
        color_sum.x += sample_color.x;
        color_sum.y += sample_color.y;
        color_sum.z += sample_color.z;
    }

}    // namespace

namespace render {

    void ray_trace(pov const & pov, parse::config const & cfg, parse::scene_context const & scene) {
        std::array<vector, GRAD_NORM_VAL * 2 + 1> background_gradient{};
        precalcular_gradiente(cfg, background_gradient);    // Precalcular valores constantes
        vector const delta_x           = pov.vector_ph.scalar_division(pov.tamanio_imagen[0]);
        vector const delta_y           = pov.vector_pv.scalar_division(pov.tamanio_imagen[1]);
        int const width                = pov.tamanio_imagen[0];
        int const height               = pov.tamanio_imagen[1];
        int const samples              = cfg.samples_per_pixel;
        double const inv_samples = 1.0 / static_cast<double>(samples);
        double const inv_gamma       = 1.0 / cfg.gamma;
        std::mt19937_64 gen_pixel(pov.semilla);
        std::mt19937_64 gen_material(cfg.material_rng_seed);
        std::uniform_real_distribution distrib(-0.5, 0.5);
        ray ray_obj{vector{}, vector{}, 0, background_gradient};
        for (int fila = 0; fila < height; ++fila) {
            vector const row_offset =
                    delta_y.scalar_multiply(fila);    // Precalcular parte constante de fila

            for (int col = 0; col < width; ++col) {
                vector color_sum{0.0, 0.0, 0.0};
                vector const col_offset =
                        delta_x.scalar_multiply(col);    // Precalcular posición base del pixel
                vector const pixel_base = pov.origen + col_offset + row_offset;

                for (int n_ray = 0; n_ray < samples; ++n_ray) {
                    double const rand_x = distrib(gen_pixel);
                    double const rand_y = distrib(gen_pixel);
                    vector const pixel_pos{pixel_base.x + delta_x.x * rand_x + delta_y.x * rand_y,
                                                                   pixel_base.y + delta_x.y * rand_x + delta_y.y * rand_y,
                                                                   pixel_base.z + delta_x.z * rand_x + delta_y.z * rand_y};
                    change_ray(ray_obj, pov, pixel_pos);
                    vector const sample_color = calculate_colors(scene, ray_obj, gen_material, cfg.max_depth);
                    sum_color(color_sum, sample_color);
                }
                render::vector const avg_rgb{color_sum.x * inv_samples, color_sum.y * inv_samples,
                                                                           color_sum.z * inv_samples};
                save_color(avg_rgb, inv_gamma);
            }
        }
    }

}    // namespace render