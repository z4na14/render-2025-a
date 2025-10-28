#ifndef RENDER_VECTOR_HPP
#define RENDER_VECTOR_HPP

#include <array>

namespace render {

  struct vector {
    double x, y, z;

    vector(double const cx, double const cy, double const cz) : x{cx}, y{cy}, z{cz} { }
    vector(): x{0}, y{0}, z{0} { }

    // Función que devuelve la magnitud del vector
    [[nodiscard]] double magnitude() const;

    // Función que devuelve el vector normalizado
    [[nodiscard]] vector normalize() const;

    // Función que devuelve el vector multiplicado por -1
    [[nodiscard]] vector invert() const;

    // Función que devuelve la suma de dos vectores
    [[nodiscard]] vector operator+(vector const & other) const;

    // Función que devuelve la resta de dos vectores
    [[nodiscard]] vector operator-(vector const & other) const;

    [[nodiscard]] bool operator==(vector const & other) const;

    // Función que devuelve el resultado de multiplicar las coordenadas del vector por un escalar
    [[nodiscard]] vector scalar_multiply(double scalar) const;

    // Función que devuelve el resultado de dividir las coordenadas del vector entre un escalar
    [[nodiscard]] vector scalar_division(double scalar) const;

    // Función que devuelve el producto escalar de dos vectores
    [[nodiscard]] double scalar_product(vector const & other) const;

    // Función que devuelve el producto vectorial de dos vectores
    [[nodiscard]] vector cross_product(vector const & other) const;

    // Función que devuelve en un vector las coordenadas
    [[nodiscard]] std::array<double, 3> get_coordinates() const;
  };

}  // namespace render

namespace util {

  double get_radians(double degrees);

}

#endif
