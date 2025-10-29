#ifndef RAY_HPP
#define RAY_HPP

#include "shape.hpp"
#include "vector.hpp"

namespace render {

  struct ray {
    vector origin;             // Origen del rayo (Or)
    vector direction;          // Dirección del rayo (dr)
    vector normal;             // Normal a la superficie de intersección
    bool intersection;         // Indica si hay intersección
    double distance;           // Distancia del objeto antes del rebote
    parse::material material;  // Material del objeto con el que rebota
    int depth;                 // Número de rebotes del rayo

    ray(vector const & o, vector const & d, bool const i, double const u, int p)
        : origin{o}, direction{d}, intersection(i), distance(u), depth(p) { }

    // Origen del siguiente rayo, es el punto de intersección
    [[nodiscard]] vector at(double const lambda) const {
      return origin + direction.scalar_multiply(lambda);
    }
  };

  void assign_ray(ray & ray, double distance, vector const & normal,
                  parse::material const & material);

}  // namespace render

#endif
