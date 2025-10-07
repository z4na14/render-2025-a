#ifdef DEBUG
#include <string>
#include <iostream>
#include <ctime>
#include <stdexcept>
#include <print>

#include "log.hpp"


void print_time() {
  // Coger tiempo actual
  time_t rawtime {0};
  if (time(&rawtime) == 0) {
    throw std::runtime_error("Unable to fetch time");
  }

  // Eliminar elementos innecesarios
  std::string timestamp = ctime(&rawtime);
  timestamp.erase(timestamp.end() - 5, timestamp.end());
  timestamp.erase(0, 10);

  std::print("[ {} ] ", timestamp);
}

#endif