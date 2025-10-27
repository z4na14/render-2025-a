#ifndef RAY_HPP
#define RAY_HPP

#include "vector.hpp"

namespace render {

  struct ray {
    vector origin;     // Origen del rayo (Or)
    vector direction;  // Dirección del rayo (dr)

    ray(vector const & o, vector const & d) : origin{o}, direction{d} { }

    // Evalúa el rayo en el parámetro lambda: P(λ) = Or + dr·λ
    [[nodiscard]] vector at(double lambda) const {
      return origin + direction.scalar_multiply(lambda);
    }
  };

  struct intersection {
    bool hit        = false;         // ¿Hubo intersección?
    double distance = 0.0;           // Distancia λ desde el origen
    vector position{0.0, 0.0, 0.0};  // Posición del punto de intersección
    vector normal{0.0, 0.0, 0.0};    // Vector normal en el punto
    bool front_face = true;          // ¿Normal apunta hacia afuera?

    // Método para establecer el sentido de la normal
    void set_face_normal(ray const & r, vector const & outward_normal) {
      // Si el producto escalar es negativo, el rayo viene desde fuera
      front_face = r.direction.scalar_product(outward_normal) < 0.0;
      normal     = front_face ? outward_normal : outward_normal.invert();
    }
  };

}  // namespace render

#endif
