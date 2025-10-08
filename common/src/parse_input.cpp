#include "scenario.hpp"
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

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
    auto found = parameters.find(name);
    return found->second;
  }

  // Esta función comprueba el numero de argumentos
  void arg_counter(std::istringstream & stream, std::string const & err, std::string const & name) {
    std::istringstream temp_stream(stream.str());  // Comprobación nº argumentos
    int num     = expected_param(name);
    int counter = 0;
    std::string aux;

    while (temp_stream >> aux) {
      counter++;
    }

    if (counter < num) {  // Datos insuficientes
      println(std::cerr, "Error: Invalid {0} material parameters\n{1}", name, err);
      throw;
    }

    if (counter > num) {
      println(std::cerr, "Extra data after configuration value for key: [{0}]\nExtra: {1}\n{2}",
              name, aux, err);
      throw;
    }
  }

  // Esta función crea el objeto de la esfera y le da parametros
  parse::sphere parse_sphere(std::istringstream & stream, std::string const & err) {
    arg_counter(stream, err, "sphere");
    parse::sphere obj{};
    stream >> obj.x >> obj.y >> obj.z >> obj.radius;
    if (stream.fail()) {
      println(std::cerr, "Error: Invalid sphere parameters\n{0}", err);
      throw;
    }
    return obj;
  }

  // Esta función crea el objeto del cilindro y le da parametros
  parse::cylinder parse_cylinder(std::istringstream & stream, std::string const & err) {
    arg_counter(stream, err, "cylinder");
    parse::cylinder obj{};
    stream >> obj.x >> obj.y >> obj.z >> obj.ax >> obj.ay >> obj.az >> obj.radius;
    if (stream.fail()) {
      println(std::cerr, "Error: Invalid cylinder parameters\n{0}", err);
      throw;
    }
    return obj;
  }

  // Esta función introduce los objetos en sus vectores
  void parse_obj(std::string const & type, std::istringstream & stream,
                 parse::scene_context & scene_ctx, std::string const & err) {
    if (type == "sphere") {
      parse::sphere obj = parse_sphere(stream, err);
      std::string mat_name;  // mat_name = nombre del material
      stream >> mat_name;
      auto search = scene_ctx.materials.find(mat_name);

      if (search == scene_ctx.materials.end()) {  // Comprueba si existe el material
        println(std::cerr, "Error: Material not found: [{0}]\n{1}\n", mat_name, err);
        throw;  // Material no encontrado
      }
      obj.material = search->second;
      scene_ctx.spheres.push_back(obj);
      return;
    }

    if (type == "cylinder") {
      parse::cylinder obj = parse_cylinder(stream, err);
      std::string mat_name;  // mat_name = nombre del material
      stream >> mat_name;
      auto search = scene_ctx.materials.find(mat_name);

      if (search == scene_ctx.materials.end()) {  // Comprueba si existe el material
        println(std::cerr, "Error: Material not found: [{0}]\n{1}\n", mat_name, err);
        throw;  // Material no encontrado
      }
      obj.material = search->second;
      scene_ctx.cylinders.push_back(obj);
      return;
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
      println(std::cerr, "Error: Invalid {0} parameters\n{1}", type, err);
      throw;
    }

    return mat;
  }

  void parse_mat(std::string const & type, std::istringstream & stream,
                 parse::scene_context & scene_ctx, std::string const & err) {
    std::string name;
    stream >> name;  // La segunda palabra de stream es el nombre del material
    parse::material mat = mat_param(type, stream, err);

    if (scene_ctx.materials.contains(name)) {  // Material duplicado
      println(std::cerr, "Error: Material with name [{0}] already exists\n{1}\n", name, err);
      throw;
    }

    scene_ctx.materials.insert({name, mat});
  }

}  // namespace

namespace parse {

  // Función para obtener el contexto del escenario
  scene_context parse_scenario(std::string const & path) {
    scene_context scene_ctx{{}, {}, {}};
    std::ifstream file(path);

    if (!file) {
      println(std::cerr, "Error: File could not be opened");
      throw;
    }

    std::string text;   // Esta variable contiene la línea
    std::string first;  // Esta variable sera la primera palabra de cada línea
    std::string err;

    while (std::getline(file, text)) {  // Lectura del archivo

      std::istringstream stream(text);
      stream >> first;
      err = "Línea: " + text;

      if (text.find_first_not_of(" \t\r") == std::string::npos) {
        // Si la linea esta vacía o llena de tab/espacios ir a la próxima iteración
        continue;
      }
      if (first.back() == ':') {  // Tratamiento de errores en formato
        first.pop_back();
      } else {
        println(std::cerr, "Error: Invalid format ':' not found\n{0}", err);
        throw;
      }
      if (first == "matte" or first == "metal" or first == "refractive") {
        parse_mat(first, stream, scene_ctx, err);
      } else if (first == "sphere" or first == "cylinder") {
        parse_obj(first, stream, scene_ctx, err);
      } else {
        println(std::cerr, "Error: Unknown scene entity: {0}", first);
        throw;
      }
    }
    return scene_ctx;
  }

}  // namespace parse
