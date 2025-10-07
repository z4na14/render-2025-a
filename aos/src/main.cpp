#include <print>

#include "vector.hpp"

// Log handler that expands only when DEBUG mode is specified
#ifdef DEBUG
  #include "time_handler.hpp"
  #define log(...) print_time();\
  std::println(std::cout, __VA_ARGS__);
#else
  #define log(...) ((void)0)
#endif


int main() {
  log("Starting AOS rendering");
  const render::vector vec{1.0, 2.0, 3.0};
  log("Vector magnitude {}", vec.magnitude());

  std::println("{}", vec.magnitude());
}

