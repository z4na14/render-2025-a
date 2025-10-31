#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace render {

  void assign_ray(ray & ray, double const distance, vector const & normal,
                  parse::material const & material) {
    if (distance < MIN_DISTANCE or distance >= ray.distance) {
      return;  // No actualizar nada si la distancia es muy pequeña o muy grande
    }

    ray.distance = distance;
    // NO ACTUALIZAR ray.origin aquí - se actualiza después en calculate_colors

    // Almacena la normal geométrica verdadera
    ray.geometric_normal = normal;

    bool const front_face = ray.direction.scalar_product(normal) < 0.0;
    ray.outwards          = front_face;

    // Almacena la normal de sombreado (siempre "mirando" al rayo)
    ray.normal       = front_face ? normal : normal.invert();
    ray.intersection = true;
    ray.material     = material;
  }

}  // namespace render
