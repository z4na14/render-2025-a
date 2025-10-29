#ifndef PARSE_SCENARIO_HPP
#define PARSE_SCENARIO_HPP

#include <string>
#include <unordered_map>
#include <vector>

#include "cylinder.hpp"
#include "sphere.hpp"

namespace parse {

  // Este struct contiene las estructuras de datos necesarias para el raytrace
  struct scene_context {
    std::vector<objects::sphere> spheres;
    std::vector<objects::cylinder> cylinders;
    std::unordered_map<std::string, material> materials;
  };

  scene_context parse_scenario(std::string const & path);

}  // namespace parse

#endif
