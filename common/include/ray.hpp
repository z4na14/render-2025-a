#ifndef RAY_HPP
#define RAY_HPP

#include "vector.hpp"

namespace render {

  struct ray {
    vector origin;      // Origen del rayo (Or)
    vector direction;   // Dirección del rayo (dr)
    bool intersection;  // Indica si hay intersección

    ray(vector const & o, vector const & d, bool const & i)
        : origin{o}, direction{d}, intersection(i) { }

    // Origen del siguiente rayo, es el punto de intersección
    [[nodiscard]] vector at(double lambda) const {
      return origin + direction.scalar_multiply(lambda);
    }
  };

}  // namespace render

#endif
