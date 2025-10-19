#ifndef OUTPUT_AOS_HPP
#define OUTPUT_AOS_HPP

#include <string>

#include "color_aos.hpp"

namespace render {

  void write_color(std::vector<color_storage> const & image, std::string const & path, int width,
                   int height);

}
#endif
