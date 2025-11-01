#include <format>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include "cylinder.hpp"
#include "logging.hpp"
#include "scenario.hpp"
#include "sphere.hpp"
#include "shape.hpp"

std::unordered_map<std::string, int> const parameters = {
  // Unordered map con el número total de argumentos esperados
  {     "metal", 6},
  {    "sphere", 6},
  {     "matte", 5},
  {"refractive", 3},
  {  "cylinder", 9},
};

namespace {

  // Esta función devuelve el número de parametros esperados para los componentes
  int expected_param(std::string const & name) {
    auto const found = parameters.find(name);
    return found->second;
  }

  // Esta función comprueba el numero de argumentos
  void arg_counter(std::istringstream const & stream, std::string const & err,
                   std::string const & name) {
    std::istringstream temp_stream(stream.str());  // Comprobación nº argumentos
    int const num = expected_param(name);
    int counter   = 0;
    std::string aux{0};
    (void) err;  // Evitar el error de variable sin usar cuando estamos en modo Release

    temp_stream >> aux;
    if (!temp_stream.eof()) { ++counter; }

    while (!temp_stream.eof()) {
      temp_stream >> aux;
      ++counter;
    }

    if (counter < num) {  // Datos insuficientes
      util::log(std::cerr, std::format("Error: Invalid {} material parameters\n{}", name, err));
      throw std::runtime_error("Invalid material parameters");
    }

    if (counter > num) {
      util::log(std::cerr,
                std::format("Extra data after configuration value for key: [{0}]\nExtra: {1}\n{2}",
                            name, aux, err));
      throw std::runtime_error("Invalid material parameters");
    }
  }

  // Esta función crea el objeto de la esfera y le da parametros
  objects::sphere parse_sphere(std::istringstream & stream, std::string const & err) {
    arg_counter(stream, err, "sphere");

    double x{0};
    double y{0};
    double z{0};
    double radius{0};

    stream >> x >> y >> z >> radius;
    objects::sphere const obj{x, y, z, radius};

    if (stream.fail()) {
      util::log(std::cerr, std::format("Error: Invalid sphere parameters\n{}", err));
      throw std::runtime_error("Invalid sphere parameters");
    }

    return obj;
  }

  // Esta función crea el objeto del cilindro y le da parametros
  objects::cylinder parse_cylinder(std::istringstream & stream, std::string const & err) {
    arg_counter(stream, err, "cylinder");

    double x{0};
    double y{0};
    double z{0};
    double ax{0};
    double ay{0};
    double az{0};
    double r{0};

    stream >> x >> y >> z >> r >> ax >> ay >> az;
    objects::cylinder obj{x, y, z, r};
    obj.direction = render::vector{ax, ay, az};

    if (stream.fail()) {
      util::log(std::cerr, std::format("Error: Invalid cylinder parameters\n{}", err));
      throw std::runtime_error("Invalid cylinder parameters");
    }

    return obj;
  }

  // Esta función introduce los objetos en sus vectores
  void parse_obj(std::string const & type, std::istringstream & stream,
                 parse::scene_context & scene_ctx, std::string const & err) {
    if (type == "sphere") {
      objects::sphere obj = parse_sphere(stream, err);
      std::string mat_name{0};  // mat_name = nombre del material
      stream >> mat_name;
      auto const search = scene_ctx.materials.find(mat_name);

      if (search == scene_ctx.materials.end()) {  // Comprueba si existe el material
        util::log(std::cerr, std::format("Error: Material not found [{}]\n{}", mat_name, err));
        throw std::runtime_error("Material not found");
      }

      obj.material = search->second;
      scene_ctx.spheres.push_back(obj);
    }

    if (type == "cylinder") {
      objects::cylinder obj = parse_cylinder(stream, err);
      std::string mat_name{0};  // mat_name = nombre del material
      stream >> mat_name;
      auto const search = scene_ctx.materials.find(mat_name);

      if (search == scene_ctx.materials.end()) {  // Comprueba si existe el material
        util::log(std::cerr, std::format("Error: Material not found [{}]\n{}", mat_name, err));
        throw std::runtime_error("Material not found");  // Material no encontrado
      }
      obj.material = search->second;
      scene_ctx.cylinders.push_back(obj);
    }
  }

  // Esta función le pone los parametros al material
  parse::material mat_param(std::string const & type, std::istringstream & stream,
                            std::string const & err) {
    arg_counter(stream, err, type);
    parse::material mat(type);
    double param = 0;

    while (stream >> param) {           // Si el stream falla, se detiene el loop
      mat.parameters.push_back(param);  // Por eso el stream-fail se hace fuera
    }

    if (stream.fail() and !stream.eof()) {
      util::log(std::cerr, std::format("Error: Invalid {} parameters\n{}", type, err));
      throw std::runtime_error("Invalid material parameters");
    }

    return mat;
  }

  void parse_mat(std::string const & type, std::istringstream & stream,
                 parse::scene_context & scene_ctx, std::string const & err) {
    std::string name{0};
    stream >> name;  // La segunda palabra de stream es el nombre del material
    parse::material const mat = mat_param(type, stream, err);

    if (scene_ctx.materials.contains(name)) {  // Material duplicado
      util::log(std::cerr,
                std::format("Error: Material with name [{}] already exists\n{}", name, err));
      throw std::runtime_error(std::format("Material with name [ {} ] already exists", name));
    }

    scene_ctx.materials.insert({name, mat});
  }

}  // namespace

namespace parse {

  // Función para obtener el contexto del escenario
  scene_context parse_scenario(std::string const & path) {
    scene_context scene_ctx{{}, {}, {}};
    std::ifstream file(path);

    if (!static_cast<bool>(file)) {
      util::log(std::cerr, "Error: File could not be opened");
      throw std::runtime_error("File could not be opened");
    }

    std::string text{0};   // Esta variable contiene la línea
    std::string first{0};  // Esta variable sera la primera palabra de cada línea
    std::string err{0};

    while (std::getline(file, text)) {  // Lectura del archivo

      std::istringstream stream(text);
      stream >> first;
      err = std::format("Línea: {}", text);

      if (text.find_first_not_of(" \t\r") == std::string::npos) {
        // Si la linea esta vacía o llena de tab/espacios ir a la próxima iteración
        continue;
      }
      if (first.back() == ':') {  // Tratamiento de errores en formato
        first.pop_back();
      } else {
        util::log(std::cerr, std::format("Error: Invalid format ':' not found\n{}", err));
        throw std::runtime_error("Invalid format ':' not found");
      }
      if (first == "matte" or first == "metal" or first == "refractive") {
        parse_mat(first, stream, scene_ctx, err);
      } else if (first == "sphere" or first == "cylinder") {
        parse_obj(first, stream, scene_ctx, err);
      } else {
        util::log(std::cerr, std::format("Error: Unknown scene entity: {}", first));
        throw std::runtime_error("Unknown scene entity");
      }
    }
    return scene_ctx;
  }

}  // namespace parse
