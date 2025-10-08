#ifndef LOG_HANDLER_HPP
#define LOG_HANDLER_HPP

#include <iostream>
#include <print>


// Log handler that expands only when DEBUG mode is specified
#ifdef DEBUG
  #define log_info(...) print_time(std::cout);\
  std::println(std::cout, __VA_ARGS__)

  #define log_err(...) print_time(std::cerr);\
  std::println(std::cerr, __VA_ARGS__)
#else
  #define log_info(...) ((void)0)
  #define log_err(...) ((void)0)
#endif

void print_time(std::ostream& stream);

#endif //LOG_HANDLER_HPP
