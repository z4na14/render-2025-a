#ifndef COLOR_AOS_HPP
#define COLOR_AOS_HPP

#include <vector>


namespace render {

  struct color_storage {
    int r, g, b;
  };
  const extern std::vector<color_storage> vector_aos;

}  // namespace render
#endif
