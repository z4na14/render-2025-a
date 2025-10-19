#ifndef COLOR_SOA_HPP
#define COLOR_SOA_HPP

#include <vector>

namespace render {

  // La estructura de datos en SoA para almacenar colores
  struct color_storage {
    // Struct que almacenará el color de cada pixel
    std::vector<int> r, g, b;  // Arrays con el componente rojo, verde y azul
  };

  void save_color(color_storage const & image);

}  // namespace render
#endif
