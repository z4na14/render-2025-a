#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "vector.hpp"
#include <string>
#include <vector>

namespace parse {

  struct material {
    std::string type;
    std::vector<double> parameters;

    explicit material(std::string type_d) : type{std::move(type_d)} { parameters.reserve(4); }

    material() : type{"mate"} { parameters.reserve(4); }  // Default constructor
  };

}  // namespace parse

namespace objects {

  class shape {
  protected:
    double x, y, z;

  public:
    parse::material material;

    [[nodiscard]] render::vector return_coordinates() const { return render::vector{x, y, z}; }

    shape(double const dx, double const dy, double const dz) : x(dx), y(dy), z(dz) { }

    void print_coords();
  };

}  // namespace objects

#endif  // SHAPE_HPP
