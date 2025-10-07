#include <string>
#include <print>
#include <iostream>
#include <gsl/gsl>

#include "vector.hpp"
#include "log.hpp"


int main()
try {
  log("Starting AOS rendering");
  const render::vector vec{1.0, 2.0, 3.0};
  log("Vector magnitude {}", vec.magnitude());
}

catch (std::runtime_error & e) {
  log("Error: {}", e.what());
  return -1;
}
