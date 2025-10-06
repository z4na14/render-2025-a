// Cabecera para el archivo parse_input.cpp//
#ifndef PARSE_INPUT_HPP
#define PARSE_INPUT_HPP

#include <string>
#include <vector>

namespace parse {

  // Se definen 2 structs para guardar los datos del archivo de escenario

  struct material {
    std::string name;               // Nombre del material
    int type;                       // Tipo de material: //0 = Matte, 1 = Metal, 2 = Refractive
    std::vector<float> parameters;  // Parametros del material
  };

  struct object {
    material material;
    int type;                       // Tipo de objeto: 0 = Sphere, 1 = Cylinder
    std::vector<float> parameters;  // Parametros del objeto
  };

}  // namespace parse

#endif
