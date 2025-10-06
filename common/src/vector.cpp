#include <cmath>
#include <array>

#include "vector.hpp"


namespace render {

  //Funcion para calcular la magnitud de un vector
  double vector::magnitude() const {
    return std::sqrt(x * x + y * y + z * z);
  }

  //Funcion para devolver un vector normalizado
  vector vector::normalize() const {
    const double magnitude = vector::magnitude();
    return vector{x/magnitude, y/magnitude, z/magnitude};
  }

  //Funcion que devuelve la suma de dos vectores
   vector vector::operator+(const vector& other) const {
    return vector{x + other.x, y + other.y, z + other.z};
  }

  //Funcion que devuelve la resta de dos vectores
  vector vector::operator-(const vector& other) const {
    return vector{x - other.x, y - other.y, z - other.z};
  }

  //Funcion que devuelve el resultado de multiplicar un vector por un escalar
  vector vector::scalar_multiply(const double scalar) const {
    return vector{x * scalar, y * scalar, z * scalar};
  }

  //Funcion para resolver el producto escalar entre dos vectores
  double vector::scalar_product(const vector& other) const {
    return x * other.x + other.y * y + other.z * z;
  }

  //Funcion para resolver el producto vectorial entre dos vectores
  vector vector::cross_product(const vector& other) const {
    return vector{y * other.z - z * other.y,
                  z * other.x - x * other.z,
                  x * other.y - y * other.x};
  }

  //Funcion que devuelve las coordenadas del vector
  std::array<double, 3> vector::get_coordinates() const {
    return {x, y, z};
  }

}  // namespace render
