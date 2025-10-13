#ifndef COLOR_AOS_HPP
#define COLOR_AOS_HPP

#include <vector>

namespace render {

  struct color_storage {
    int x, y, z;
    int r, g, b;
  };

  std::vector<color_storage> vector_aos;

  // Guarda la información de cada pixel en el array
  // usadolo como interfaz general para ambos algoritmos
  void save_color();

}  // namespace render
#endif
