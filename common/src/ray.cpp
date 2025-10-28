#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"
#include <utility>

namespace render {

  void assign_ray(render::ray & ray, double distance, render::vector normal,
                  parse::material material) {
    ray.distance     = distance;
    ray.origin       = ray.at(distance);
    ray.normal       = normal;
    ray.intersection = true;
    ray.material     = std::move(material);
  }

}  // namespace render
