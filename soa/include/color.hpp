#ifndef COLOR_SOA_HPP
#define COLOR_SOA_HPP

#include <vector>

namespace render {

  struct color_storage {
    // Struct que almacenará la posición y color de cada pixel
    int x, y, z;  // Posición del pixel
    int r, g, b;  // Color del pixel
  };

  std::vector<color_storage> vector_soa;
  void save_color();

}  // namespace render
#endif
