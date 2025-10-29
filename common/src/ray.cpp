#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace render {

  void assign_ray(ray & ray, double const distance, vector const & normal,
                  parse::material const & material) {
    if (distance < MIN_DISTANCE)
    {  // Si la distancia es menor que 10^-3, no se cambia el rayo y no hay intersección
      ray.intersection = false;
      return;
    }
    ray.distance          = distance;
    ray.origin            = ray.at(distance);
    bool const front_face = ray.direction.scalar_product(normal) < 0.0;
    ray.outwards          = front_face;
    ray.normal            = front_face ? normal : normal.invert();
    ray.intersection      = true;
    ray.material          = material;
  }

}  // namespace render
