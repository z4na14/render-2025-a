// Funciones para leer los archivos de entrada
#include "scenario.hpp"
#include <cstring>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Función para devolver número esperado de parámetros
namespace parse {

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
                 std::vector<object> & scenario, std::vector<material> const & materials,
                 std::string const & err) {
    object obj;
    obj.type = type;
    std::string aux;
    int num     = expected_param(type);
    float param = 0;
    for (int i = 0; i < num; i++) {  // El loop se repite tantas veces como parametros esperados hay
      try {             // Si se detecta que el número de parametros es incorrecto hay un error
        stream >> aux;  // Si no se detecta un error, el parametro se introduce al struct
        param = std::stof(aux);
        obj.parameters.push_back(param);
      } catch (std::exception const & e) {
        std::cerr << "Invalid " << type << "parameters";
        return;
      }
    }
    std::string aux_name;
    stream >> aux_name;
    for (material const & mat : materials)
    {  // El loop e repite por cada los elementos del vector de materiales
      if (mat.name == aux_name)
      {                      // En el caso de que coincidan, el material se pone en el atributo
        obj.material = mat;  // En caso que no coincidan, se da un error de material no existente
        scenario.push_back(obj);
      }
    }
    std::cerr << "Error: Material not found: []" << aux_name << "]\n" << err;
  }

  // Función para obtener los objetos del escenario
  std::vector<object> parse_scenario(std::string const & path) {
    std::vector<material> materials;  // El vector que almacena los materiales
    std::vector<object> scenario;     // El vector que se devolverá al final
    std::ifstream file(path);

    if (!file) {
      std::cerr << "Error: File could not be opened\n";
      return {};  // Devuelve un vector vacio al no poder abrir el archivo
    }

    std::string text;
    std::string first;  // Esta variable sera la primera palabra de cada línea
    material mt;        // Variable para guardar materiales
    object obj;         // Variable para guardar objetos

    while (std::getline(file, text)) {  // Lectura del archivo

      std::istringstream stream(text);
      stream >> first;
      std::string err = "Línea: " + text;

      if (first.back() == ':') {  // Tratamiento de errores en formato

        first.pop_back();
      } else {
        std::cerr << "Error: Invalid format ':' not found\n" << err << "\n";
        return {};
      }

      if (first == "matte" or first == "metal" or first == "refractive") {
        mt.type = first;  // CAMBIAR POR FUNCIÓN oiwjdoiajdoawijdawodjawjdoiajwoaidjoawid
        stream >> mt.name;
        materials.push_back(mt);
      } else if (first == "sphere" or first == "cylinder") {
        parse_obj(first, stream, scenario, materials, err);
      } else {
        std::cerr << "Error: Unknown scene entity: " << first << "\n";
        return {};
      }
    }

    return scenario;
  }

}  // namespace parse
