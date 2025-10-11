#ifndef COMMON_RELEASE_LOGGING_HPP
#define COMMON_RELEASE_LOGGING_HPP

#include <iostream>
#include <string>

namespace util {

  void print_time(std::ostream& stream);

  inline void log([[maybe_unused]] std::ostream & out,
                  [[maybe_unused]] std::string const & message) { }

}  // namespace util

#endif  // COMMON_RELEASE_LOGGING_HPP