#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace render {

  void assign_ray(ray & ray, double const distance, vector const & normal,
                  parse::material const & material) {
    ray.distance          = distance;
    ray.origin            = ray.at(distance);
    bool const front_face = ray.direction.scalar_product(normal) < 0.0;
    ray.normal            = front_face ? normal : normal.invert();
    ray.intersection      = true;
    ray.material          = material;
  }

}  // namespace render
