#include <print>
#include <iostream>

#include "vector.hpp"
#include "log_handler.hpp"
#include "shapes/sphere.hpp"


int main() {
  log_info("Starting AOS rendering");
  const render::vector vec{1.0, 2.0, 3.0};
  log_info("Vector magnitude {}", vec.magnitude());

  log_err("Vector magnitude {}", vec.magnitude());

  std::println(std::cerr, "{}", vec.magnitude());

  shapes::Sphere esfera1 {1, 2, 3, 2};
  esfera1.print_coords();
}
