#include <cmath>

#include "vector.hpp"

#include <numbers>

namespace render {

  // Funcion para calcular la magnitud de un vector
  double vector::magnitude() const {
    return std::sqrt(std::pow(x, 2) + std::pow(y, 2) + std::pow(z, 2));
  }

  // Funcion para devolver un vector normalizado
  vector vector::normalize() const {
    double const magnitude = vector::magnitude();
    return vector{x / magnitude, y / magnitude, z / magnitude};
  }

  // Funcion que devuelve el vector multiplicado por -1
  vector vector::invert() const {
    return vector{-x, -y, -z};
  }

  // Funcion que devuelve la suma de dos vectores
  vector vector::operator+(vector const & other) const {
    return vector{x + other.x, y + other.y, z + other.z};
  }

  // Funcion que devuelve la resta de dos vectores
  vector vector::operator-(vector const & other) const {
    return vector{x - other.x, y - other.y, z - other.z};
  }

  // Funcion que comprueba si dos vectores son iguales
  bool vector::operator==(vector const & other) const {
    return x == other.x and y == other.y and z == other.z;
  }

  vector vector::operator*(vector const & other) const {
    return vector{x * other.x, y * other.y, z * other.z};
  }

  // Funcion que devuelve el resultado de multiplicar un vector por un escalar
  vector vector::scalar_multiply(double const scalar) const {
    return vector{x * scalar, y * scalar, z * scalar};
  }

  // Función que devuelve el resultado de dividir el vector entre un escalar
  vector vector::scalar_division(double const scalar) const {
    return vector{x / scalar, y / scalar, z / scalar};
  }

  // Funcion para resolver el producto escalar entre dos vectores
  double vector::scalar_product(vector const & other) const {
    return x * other.x + other.y * y + other.z * z;
  }

  // Funcion para resolver el producto vectorial entre dos vectores
  vector vector::cross_product(vector const & other) const {
    return vector{y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x};
  }

}  // namespace render

namespace util {

  double get_radians(double const degrees) {
    return degrees * std::numbers::pi / 180.0;
  }

}  // namespace util
