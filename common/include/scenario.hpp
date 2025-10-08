// Cabecera para el archivo parse_input.cpp//
#ifndef PARSE_INPUT_HPP
#define PARSE_INPUT_HPP

#include <string>
#include <unordered_map>
#include <vector>


namespace parse {

  enum types {
    metal = 4,
    refractive =  1,
    matte = 3
  };

  struct material {
    std::string type;                // Tipo de material
    std::vector<double> parameters;  // Parametros del material

    material(std::string type, std::vector<double> parameters) : type{std::move(type)}, parameters{parameters} {
      parameters.reserve(4);
    }
  };

  struct object {
    material material;
    std::string type;                // Tipo de objeto
    std::vector<double> parameters;  // Parametros del objeto
  };

  struct scene_context {
    std::vector<object> scenario;   // CILINDERS (CAMBIAR!)
    std::vector<object> scenario2;  // SPHEERS   (CAMBIAR!)
    std::unordered_map<std::string, material> materials;
  };

  std::vector<object> parse_scenario(std::string const & path);

}  // namespace parse

#endif
