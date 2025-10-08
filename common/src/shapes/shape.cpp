#include <vector>
#include <print>

#include "shapes/shape.hpp"
#include "log_handler.hpp"


namespace objects {
  void shape::print_coords() {
    log_info("X: {0}, Y: {1}, Z: {2}", x, y, z);
  }
}
