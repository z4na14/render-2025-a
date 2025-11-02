#ifndef COMMON_DEBUG_LOGGING_HPP
#define COMMON_DEBUG_LOGGING_HPP

#include <iostream>
#include <string>

namespace util {

  void print_time(std::ostream & stream);

  inline void log(std::ostream & out, std::string const & message) {
    print_time(out);
    out << "[ LOG ]" << message << "\n";
  }

}  // namespace util

#endif  // COMMON_DEBUG_LOGGING_HPP
