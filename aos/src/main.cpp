#include <string>
#include <gsl/gsl>

#include "vector.hpp"
#include "log.hpp"

int main() {
  using namespace std::string_literals;

  log("Starting AOS rendering");
  render::vector vec{1.0, 2.0, 3.0};
  log("Vector magnitude {%f}", vec.magnitude());
}
