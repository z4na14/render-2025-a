#ifdef DEBUG
#include <string>
#include <iostream>
#include <ctime>

#include "log.hpp"


void print_time() {
  // Coger tiempo actual
  time_t rawtime = 0;
  time(&rawtime);

  // Eliminar elementos innecesarios
  std::string timestamp = ctime(&rawtime);
  timestamp.erase(timestamp.end() - 5, timestamp.end());
  timestamp.erase(0, 10);

  std::cout << timestamp << ' ';
}

#endif