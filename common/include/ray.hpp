#ifndef RAY_HPP
#define RAY_HPP

#include "shape.hpp"
#include "vector.hpp"

namespace render {

  int constexpr GRAD_NORM_VAL = 1'000;

  struct ray {
    vector origin;      // Origen del rayo (Or)
    vector direction;   // Dirección del rayo (dr)
    vector normal;      // Normal a la superficie de intersección
    bool outwards{};    // Indica si la dirección del nuevo rayo es hacia dentro o hacia afuera
    bool intersection;  // Indica si hay intersección
    double distance;    // Distancia del objeto antes del rebote
    parse::material material;  // Material del objeto con el que rebota
    int depth;                 // Número de rebotes del rayo
    std::array<render::vector, GRAD_NORM_VAL * 2 + 1>
        background;  // Gradiente del fondo para obtener color del fondo

    ray(vector const & origin, vector const & direction, bool const intersection,
        double const distance, int depth,
        std::array<render::vector, GRAD_NORM_VAL * 2 + 1> const & background)
        : origin{origin}, direction{direction}, intersection(intersection), distance(distance),
          depth(depth), background{background} { }

    // Origen del siguiente rayo, es el punto de intersección
    [[nodiscard]] vector at(double const lambda) const {
      return origin + direction.scalar_multiply(lambda);
    }
  };

  void assign_ray(ray & ray, double distance, vector const & normal,
                  parse::material const & material);

}  // namespace render

#endif
