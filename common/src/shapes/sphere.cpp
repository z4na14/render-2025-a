#include "shapes/sphere.hpp"
#include "log_handler.hpp"


namespace shapes {

  int Sphere::count = 0;
  void Sphere::print_coords() {
    log_info("X: {0}, Y: {1}, Z: {2}", x, y, z);
  }

}
