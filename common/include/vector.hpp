#ifndef RENDER_VECTOR_HPP
#define RENDER_VECTOR_HPP

#include <cmath>
#include <numbers>

namespace render {

  struct vector {
    double x, y, z;

    // Optimización: constexpr para constructor
    constexpr vector(double const cx, double const cy, double const cz) : x{cx}, y{cy}, z{cz} { }

    constexpr vector() : x{0}, y{0}, z{0} { }

    // Optimización: marcar funciones pequeñas como inline
    [[nodiscard]] double magnitude() const {
      return std::sqrt(x * x + y * y + z * z);
    }

    // Optimización: función para magnitud al cuadrado (evita sqrt)
    [[nodiscard]] constexpr double magnitude_squared() const {
      return x * x + y * y + z * z;
    }

    [[nodiscard]] vector normalize() const {
      double const inv_mag = 1.0 / std::sqrt(x * x + y * y + z * z);
      return vector{x * inv_mag, y * inv_mag, z * inv_mag};
    }

    [[nodiscard]] constexpr vector invert() const {
      return vector{-x, -y, -z};
    }

    [[nodiscard]] constexpr vector operator+(vector const & other) const {
      return vector{x + other.x, y + other.y, z + other.z};
    }

    [[nodiscard]] constexpr vector operator-(vector const & other) const {
      return vector{x - other.x, y - other.y, z - other.z};
    }

    [[nodiscard]] constexpr bool operator==(vector const & other) const {
      return x == other.x and y == other.y and z == other.z;
    }

    [[nodiscard]] constexpr vector operator*(vector const & other) const {
      return vector{x * other.x, y * other.y, z * other.z};
    }

    [[nodiscard]] constexpr vector scalar_multiply(double scalar) const {
      return vector{x * scalar, y * scalar, z * scalar};
    }

    [[nodiscard]] vector scalar_division(double scalar) const {
      double const inv_scalar = 1.0 / scalar;
      return vector{x * inv_scalar, y * inv_scalar, z * inv_scalar};
    }

    [[nodiscard]] constexpr double scalar_product(vector const & other) const {
      return x * other.x + y * other.y + z * other.z;
    }

    [[nodiscard]] constexpr vector cross_product(vector const & other) const {
      return vector{
        y * other.z - z * other.y,
        z * other.x - x * other.z,
        x * other.y - y * other.x
      };
    }
  };

}  // namespace render

namespace util {

  constexpr double get_radians(double const degrees) {
    return degrees * std::numbers::pi / 180.0;
  }

}

#endif