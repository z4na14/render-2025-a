// Cabecera para el archivo parse_input.cpp//
#ifndef PARSE_SCENARIO_HPP
#define PARSE_SCENARIO_HPP

#include <string>
#include <unordered_map>
#include <vector>

namespace parse {

  // namespace parse

  struct material {
    std::string type;
    std::vector<double> parameters;

    material() { parameters.reserve(4); }  // Default constructor

    material(std::string type) : type{std::move(type)} { parameters.reserve(4); }
  };

  struct sphere {
    double x = 0.0, y = 0.0, z = 0.0, radius = 0.0;  // Coordenadas del objeto
    material material;
  };

  struct cylinder {
    double x = 0.0, y = 0.0, z = 0.0, ax = 0.0, ay = 0.0, az = 0.0,
           radius = 0.0;  // Coordenadas del objeto
    material material;
  };

  struct scene_context {
    std::vector<sphere> spheres;
    std::vector<cylinder> cylinders;
    std::unordered_map<std::string, material> materials;
  };

  scene_context parse_scenario(std::string const & path);

}  // namespace parse

#endif
