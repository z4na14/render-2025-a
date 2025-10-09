#ifndef CILINDER_HPP
#define CILINDER_HPP

#include <stdexcept>

#include "shapes/shape.hpp"
#include "vector.hpp"


namespace objects {

  extern int cylinder_count;

  class cylinder: public shape {
    double r;

  public:
    int id;
    render::vector direction;
    
    cylinder(const double dx, const double dy, const double dz, const double dr):
        shape{dx, dy, dz}, r{dr}, id(cylinder_count++),
        direction{render::vector{1, 0, 0}} {

      if (dx < 0 or dy < 0 or dz < 0 or dr < 0) {
        throw std::invalid_argument("cylinder::cylinder: All params must be positive");
      }

    };

  };

}

#endif // CILINDER_HPP
