#include <iostream>
#include <format>

#include "shapes/shape.hpp"
#include "logging.hpp"


namespace objects {
  void shape::print_coords() {
    util::log(std::cout,
      std::format("X: {}, Y: {}, Z: {}", x, y, z));
  }
}
