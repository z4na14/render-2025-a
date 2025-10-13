#ifndef SHAPE_HPP
#define SHAPE_HPP

#include <string>
#include <vector>


namespace parse {

  struct material {
    std::string type;
    std::vector<double> parameters;

    material() { parameters.reserve(4); }  // Default constructor

    material(std::string type) : type{std::move(type)} { parameters.reserve(4); }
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