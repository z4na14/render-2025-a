#include <string>
#include <iostream>
#include <format>

#include "vector.hpp"
#include "logging.hpp"


int main() {
  util::log(std::cerr, "Starting AOS rendering");
  const render::vector vec{1.0, 2.0, 3.0};
  util::log(std::cerr, "Vector magnitude");
  util::log(std::cout, std::format("Vector magnitude: {}", vec.magnitude()));
}
