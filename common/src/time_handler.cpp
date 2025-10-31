#include <ctime>
#include <iostream>
#include <print>
#include <string>

#include "logging.hpp"

namespace util {

  // Función de apoyo para imprimir el tiempo actual
  void print_time(std::ostream & stream) {
    // Coger tiempo actual
    time_t rawtime{0};
    if (time(&rawtime) == 0) {
      std::println(std::cerr, "Unable to fetch time");
      return;
    }

    // Eliminar elementos innecesarios
    std::string timestamp = ctime(&rawtime);
    timestamp.erase(timestamp.end() - 5, timestamp.end());
    timestamp.erase(0, 10);

    std::print(stream, "[ {} ] ", timestamp);
  }

}  // namespace util
