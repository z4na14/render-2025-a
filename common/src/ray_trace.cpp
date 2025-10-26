#include <iostream>
#include <vector>
#include <array>
#include <gsl/gsl>
#include <format>
#include <cstddef>

#include "config.hpp"
#include "cylinder.hpp"
#include "logging.hpp"
#include "pov.hpp"
#include "scenario.hpp"
#include "sphere.hpp"
#include "vector.hpp"
#include "ray_trace.hpp"
#include "scenario.hpp"


int constexpr GRAD_NORM_VAL = 1000;

namespace {

  // Precalculate gradient values to avoid calculating multiple times
  std::array<render::vector, GRAD_NORM_VAL * 2 + 1> background_gradient {};
  void precalculate_background_gradient(parse::config const & cfg) {

    constexpr size_t iter_max_val = static_cast<size_t>(GRAD_NORM_VAL) * 2 + 1;

    for (size_t i = 0; i < iter_max_val; ++i) {
      const double d_y = gsl::narrow_cast<int>(i) - GRAD_NORM_VAL;
      const double promedio = (d_y/GRAD_NORM_VAL + 1) / 2;

      background_gradient.at(i) =
          cfg.background_dark_color.scalar_multiply(1 - promedio) +
          cfg.background_light_color.scalar_multiply(promedio);
    }
  }

  [[nodiscard]] render::vector get_background_var(const double dir_y) {
    const size_t y_grad = static_cast<size_t>((dir_y + 1) * GRAD_NORM_VAL);
    return background_gradient.at(y_grad);
  }

  /*
  [[nodiscard]] double get_borderline(parse::scene_context const & scene) {
    // Función para calcular cual es el punto más profundo de la escena
    return 0.0;
  }*/
}

namespace render {

  // new (no estamos usando punteros tranquilo :D)

  void calculate_colors(pov const & pov, parse::config const & cfg/*, parse::scene_context & scene*/) {
    // Precalcular gradiente de fondo (inverso o no, según tu versión de precalculate_background_gradient)
    precalculate_background_gradient(cfg);

    // Precalculamos la posicion mas profunda de los elementos, y computar hasta esa posicion
    //const double borderline = get_borderline(scene);

    const double dx = pov.tamanio_ventana[0] / pov.tamanio_imagen[0];
    const double dy = pov.tamanio_ventana[1] / pov.tamanio_imagen[1];

    util::log(std::cout, std::format("dx: {}", dx));
    util::log(std::cout, std::format("dy: {}", dy));


    const vector north_unit = pov.norte.normalize();

    // Recorremos cada píxel
    for (int i = 0; i < pov.tamanio_imagen.at(1); ++i) {
      for (int j = 0; j < pov.tamanio_imagen.at(0); ++j) {

        // Posición actual del píxel en la ventana de proyección
        const vector curr_position =
            pov.origen +
            pov.vector_ph.scalar_multiply(j) +
            pov.vector_pv.scalar_multiply(i);

        // Vector unitario de dirección del rayo (desde la cámara hacia el píxel)
        const vector ray_dir = (curr_position - pov.posicion).normalize();

        // Sacar el color base del fondo
        const vector base_color = get_background_var(ray_dir.scalar_product(north_unit));

        save_color(base_color.x, base_color.y, base_color.z, cfg.inv_gamma);
      }
    }
  }

}
