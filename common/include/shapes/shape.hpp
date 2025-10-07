#ifndef SHAPE_HPP
#define SHAPE_HPP


namespace shapes {

  class Shape {
  protected:
    double x, y, z;

  public:
    Shape(const double dx, const double dy, const double dz):
      x(dx), y(dy), z(dz) {}
  };

}

#endif // SHAPE_HPP