#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace render {

  void assign_ray(ray & ray, double const distance, vector const & normal,
                  parse::material const & material) {
    ray.distance     = distance;
    ray.origin       = ray.at(distance);
    ray.normal       = normal;
    ray.intersection = true;
    ray.material     = material;
  }

}  // namespace render
