#ifndef LOG_H
#define LOG_H

#include <iostream>


// Log handler that expands only when DEBUG mode is specified
#ifdef DEBUG
  void print_time();
  #define log(...) print_time();\
    std::printf(__VA_ARGS__);\
    std::cout << '\n';

#else
  #define log(...) ((void)0)
#endif


#endif