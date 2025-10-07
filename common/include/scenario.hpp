// Cabecera para el archivo parse_input.cpp//
#ifndef PARSE_INPUT_HPP
#define PARSE_INPUT_HPP

#include <string>
#include <unordered_map>
#include <vector>

namespace parse {

  // Se definen 2 structs para guardar los datos del archivo de escenario

  struct material {
    std::string type;               // Tipo de material
    std::vector<float> parameters;  // Parametros del material
  };

  struct object {
    material material;
    std::string type;               // Tipo de objeto
    std::vector<float> parameters;  // Parametros del objeto
  };

  struct scene_context {
    std::vector<object> scenario;
    std::unordered_map<std::string, material> materials;
  };

  std::vector<parse::object> parse_scenario(std::string const & path);

}  // namespace parse

#endif
