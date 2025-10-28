#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"
#include <utility>

namespace render {

  // Función de asignación de parámetros del rayo, se llama cada vez que se encuentra una distancia
  // menor a la actual
  void assign_ray(render::ray & ray, double distance, render::vector normal,
                  parse::material material) {
    ray.distance          = distance;
    ray.origin            = ray.at(distance);
    bool const front_face = ray.direction.scalar_product(normal) < 0.0;
    ray.normal            = front_face ? normal : normal.invert();
    ray.intersection      = true;
    ray.material          = material;
  }

}  // namespace render
