#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "color_aos.hpp"
#include "logging.hpp"
#include "output_aos.hpp"

namespace render {

  void write_color(std::vector<color_storage> const & image, std::string const & path, int const width,
                   int const height) {
    std::ofstream file(path);  // Abrir el archivo para escritura
    if (!file) {
      util::log(std::cerr, "Error: File could not be opened");
      throw std::runtime_error("File could not be opened");
    }

    file << "P3\n" << width << ' ' << height << "\n255\n";  // Encabezado del archivo PPM

    std::size_t const n = image.size();
    for (std::size_t i = 0; i < n; ++i) {
      file << image[i].r << ' ' << image[i].g << ' ' << image[i].b << '\n';
    }
  }

}  // namespace render
