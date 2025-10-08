#ifndef SHAPE_HPP
#define SHAPE_HPP


namespace objects {

  class shape {
  protected:
    double x, y, z;

  public:
    shape(const double dx, const double dy, const double dz):
      x(dx), y(dy), z(dz) {}
    void print_coords();
  };

}

#endif // SHAPE_HPP