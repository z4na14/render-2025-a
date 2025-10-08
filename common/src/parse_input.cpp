#include <cstdlib>
#include <cstring>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <print>

#include "scenario.hpp"


// Función para devolver número esperado de parámetros
namespace {

  // TODO: UNORDERED MAP PARA ESTA WEA CHEN UwU :D
  int expected_param(std::string const & name) {
    if (name == "matte") {
      return 3;
    }
    if (name == "metal" or name == "sphere") {
      return 4;
    }
    if (name == "refractive") {
      return 1;
    }
    if (name == "cylinder") {
      return 7;
    }
    return -1;
  }

  void parse_obj(std::string const & type, std::istringstream & stream,
                 parse::scene_context & scene_ctx, std::string const & err) {
    parse::object obj;
    obj.type    = type;
    int num     = expected_param(type);
    double param = 0;
    for (int i = 0; i < num; i++) {  // El loop se repite tantas veces como parametros esperados hay
      try {
        std::string aux;
        stream >> aux;
        param = std::stof(aux);
        obj.parameters.push_back(param);
      } catch (std::exception const & e) {  // Tipo de dato inválido
        std::println("Error: Invalid {0} parameters\n{1}", type, err);
        std::cerr << "Error: Invalid " << type << " parameters\n" << err << "\n";
        std::exit(EXIT_FAILURE);
      }
    }
    std::string aux_name;  // Guarda nombre del material
    stream >> aux_name;
    auto search = scene_ctx.materials.find(aux_name);
    std::string extra;
    stream >> extra;  // Datos extra
    if (!extra.empty()) {
      std::cerr << "Extra data after configuration value for key: [" << type << "]\n"
                << "Extra: " << extra << "\n"
                << err << "\n";
      std::exit(EXIT_FAILURE);
    }
    if (search != scene_ctx.materials.end()) {  // Comprueba si existe el material
      obj.material = search->second;
      scene_ctx.scenario.push_back(obj);
      return;
    }
    // Material no encontrado
    std::cerr << "Error: Material not found: [" << aux_name << "]\n" << err << "\n";
    std::exit(EXIT_FAILURE);
  }

  void parse_mat(std::string const & type, std::istringstream & stream,
                 parse::scene_context & scene_ctx, std::string const & err) {
    parse::material mat;
    mat.type    = type;
    const int num     = expected_param(type);
    double param = 0;
    std::string name;
    stream >> name;                  // La segunda palabra de stream es el nombre del material

    for (int i = 0; i < num; i++) {  // El loop se repite tantas veces como parametros esperados hay
      try {
        std::string aux;
        stream >> aux;
        if (aux.empty()) {  // Datos insuficientes
          std::cerr << "Error: Invalid " << type << " material parameters\n" << err << "\n";
          std::exit(EXIT_FAILURE);
        }
        param = std::stof(aux);
        mat.parameters.push_back(param);
      } catch (std::exception const & e) {  // Tipo de dato inválido
        std::cerr << "Error: Invalid " << type << " parameters\n" << err << "\n";
        std::exit(EXIT_FAILURE);
      }
    }

    std::string extra;
    stream >> extra;  // Datos extra

    if (!extra.empty()) {
      std::cerr << "Extra data after configuration value for key: [" << type << "]\n"
                << "Extra: " << extra << "\n"
                << err << "\n";
      std::exit(EXIT_FAILURE);
    }
    if (scene_ctx.materials.contains(name)) {  // Material duplicado
      std::cerr << "Error: Material with name [" << name << "] already exists\n" << err << "\n";
      std::exit(EXIT_FAILURE);
    }
    scene_ctx.materials.insert({name, mat});
  }

}  // namespace

namespace parse {

  // Función para obtener los objetos del escenario
  std::vector<object> parse_scenario(std::string const & path) {
    scene_context scene_ctx;
    const std::unordered_map<std::string, material> materials;  // El hash table con materiales
    constexpr std::vector<object> scenario;
    scene_ctx.scenario  = scenario;
    scene_ctx.materials = materials;
    std::ifstream file(path);
    if (!file) {
      std::cerr << "Error: File could not be opened\n";
      std::exit(EXIT_FAILURE);
    }
    std::string text;   // Esta variable contiene la línea
    std::string first;  // Esta variable sera la primera palabra de cada línea
    std::string err;
    while (std::getline(file, text)) {  // Lectura del archivo
      std::istringstream stream(text);
      stream >> first;
      err = "Línea: " + text;
      if (text.empty()) {  // Si la linea esta vacía ir a la próxima iteración
        continue;
      }
      if (first.back() == ':') {  // Tratamiento de errores en formato
        first.pop_back();
      } else {
        std::cerr << "Error: Invalid format ':' not found\n" << err << "\n";
        std::exit(EXIT_FAILURE);
      }
      if (first == "matte" or first == "metal" or first == "refractive") {
        parse_mat(first, stream, scene_ctx, err);
      } else if (first == "sphere" or first == "cylinder") {
        parse_obj(first, stream, scene_ctx, err);
      } else {
        std::cerr << "Error: Unknown scene entity: " << first << "\n";
        std::exit(EXIT_FAILURE);
      }
    }
    return scene_ctx.scenario;
  }

}  // namespace parse
