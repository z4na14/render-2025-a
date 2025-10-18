#include <format>
#include <iostream>
#include <print>
#include <stdexcept>
#include <string>

#include "logging.hpp"
#include "vector.hpp"

int main(int const argc, char const * argv[]) {
  if (argc != 4) {
    util::log(std::cerr, std::format("Error: Invalid number of arguments: {}", argc - 1));
    throw std::runtime_error("Invalid number of arguments");
  }
  std::string config      = argv[1];
  std::string scene       = argv[2];
  std::string output_path = argv[3];

  std::println("Starting SOA rendering");
  render::vector vec{1.0, 2.0, 3.0};
  std::println("Vector magnitude: {}", vec.magnitude());
}
