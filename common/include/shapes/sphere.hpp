#ifndef SPHERE_HPP
#define SPHERE_HPP

#include <stdexcept>

#include "shapes/shape.hpp"
#include "vector.hpp"


namespace objects {

  extern int sphere_count;

  class sphere: public shape {
    double r;

  public:
    int id;

    sphere(const double dx, const double dy, const double dz, const double dr):
       shape{dx, dy, dz}, r(dr), id(sphere_count++) {

      if (dx < 0 or dy < 0 or dz < 0 or r < 0) {
        throw std::invalid_argument("sphere::sphere: All params must be positive");
      }
    }
  };

  extern std::vector<sphere> sphere_collection;

}


#endif // SPHERE_HPP