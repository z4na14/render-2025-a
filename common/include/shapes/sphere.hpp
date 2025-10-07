#ifndef SPHERE_HPP
#define SPHERE_HPP

#include "shapes/shape.hpp"


namespace shapes {

  class Sphere: Shape {
    double r;
    int id;

  public:
    static int count;

    Sphere(const double dx, const double dy, const double dz, const double dr):
       Shape{dx, dy, dz}, r(dr), id(++count) {};
    void print_coords();
  };

}


#endif // SPHERE_HPP