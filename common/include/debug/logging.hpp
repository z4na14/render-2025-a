#ifndef COMMON_DEBUG_LOGGING_HPP
#define COMMON_DEBUG_LOGGING_HPP

#include <print>
#include <string>
#include <iostream>

namespace util {

  void print_time(std::ostream& stream);

  inline void log(std::ostream & out, std::string const & message) {
    print_time(out);
    std::println(out, "[ LOG ] {}", message);
  }

}

#endif  // COMMON_DEBUG_LOGGING_HPP