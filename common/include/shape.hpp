#ifndef SHAPE_HPP
#define SHAPE_HPP

#include "vector.hpp"
#include <string>
#include <vector>

constexpr double MIN_DISTANCE = 1e-3;

namespace parse {

  struct material {
    std::string type;
    std::vector<double> parameters;

    explicit material(std::string type_d) : type{std::move(type_d)}, parameters{0} { parameters.reserve(4); }

    material() : type{"matte"}, parameters{0} { parameters.reserve(4); }  // Default constructor
  };

}  // namespace parse

namespace objects {

  struct shape {
    render::vector coordinates;

    parse::material material;

    shape(double const dx, double const dy, double const dz) : coordinates{dx, dy, dz} { }
  };

}  // namespace objects

#endif  // SHAPE_HPP
