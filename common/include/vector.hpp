#ifndef RENDER_VECTOR_HPP
#define RENDER_VECTOR_HPP

#include <cmath>
#include <vector>

namespace render {

  class vector {
  public:
    vector(double cx, double cy, double cz) : x{cx}, y{cy}, z{cz} {}

    //Funcion que devuelve la magnitud del vector
    [[nodiscard]] double magnitude() const;
    //Funcion que devuelve el vector normalizado
    [[nodiscard]] vector normalize() const;
    //Funcion que devuelve la suma de dos vectores
    [[nodiscard]] vector operator+(const vector& other) const;
    //Funcion que devuelve la resta de dos vectores
    [[nodiscard]] vector operator-(const vector& other) const;
    //Funcion que devuelve el resultado de multiplicar las coordenadas del vector por un escalar
    [[nodiscard]] vector scalar_multiply(double scalar) const;
    //Funcion que devuelve el producto escalar de dos vectores
    [[nodiscard]] double scalar_product(const vector& other) const;
    //Funcion que devuelve el producto vectorial de dos vectores
    [[nodiscard]] vector cross_product(const vector& other) const;
    //Funcion que devuelve en un vector las coordenadas
    [[nodiscard]] std::vector<double> get_coordinates() const;


  private:
    double x, y, z;
  };

}  // namespace render

#endif
