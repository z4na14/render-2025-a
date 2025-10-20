#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <string>
#include <vector>


namespace parse {

  struct material {
    std::string type;
    std::vector<double> parameters;

    explicit material(std::string type_d) : type{std::move(type_d)} { parameters.reserve(4); }
    material(): type{"mate"} { parameters.reserve(4); }  // Default constructor
  };

}

namespace objects {

  class shape {
  protected:
    double x, y, z;

  public:
    parse::material material;

    shape(const double dx, const double dy, const double dz):
      x(dx), y(dy), z(dz) {}
    void print_coords();
  };

}

#endif // SHAPE_HPP