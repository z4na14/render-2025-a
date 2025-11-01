#ifndef COLOR_SOA_HPP
#define COLOR_SOA_HPP

#include <vector>
#include "vector.hpp"

namespace render {

  // La estructura de datos en SoA para almacenar colores
  struct color_storage {
    // Struct que almacenará el color de cada pixel
    std::vector<int> r, g, b;  // Arrays con el componente rojo, verde y azul
  };

  inline color_storage & get_structure_soa() {
    static color_storage color;
    return color;
  }
  void save_color(vector const & rgb, double const inv_gamma);

}  // namespace render
#endif
