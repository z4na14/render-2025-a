#ifndef SPHERE_HPP
#define SPHERE_HPP

#include <stdexcept>

#include "shape.hpp"


namespace objects {

  extern int sphere_count;

  class sphere: public shape {
    double r;

  public:
    int id;

    sphere(const double dx, const double dy, const double dz, const double dr):
       shape{dx, dy, dz}, r(dr), id(sphere_count++) {

      if (r < 0) {
        throw std::invalid_argument("sphere::sphere: Radius must be positive");
      }

    }
  };

}


#endif // SPHERE_HPP