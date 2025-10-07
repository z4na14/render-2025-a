#ifndef LOG_HPP
#define LOG_HPP

#include <iostream>


// Log handler that expands only when DEBUG mode is specified
#ifdef DEBUG
  void print_time();
  #define log(...) print_time();\
    std::println(__VA_ARGS__);

#else
  #define log(...) ((void)0)
#endif


#endif