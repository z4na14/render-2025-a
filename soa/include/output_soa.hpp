#ifndef OUTPUT_SOA_HPP
#define OUTPUT_SOA_HPP

#include <string>

#include "color_soa.hpp"

namespace render {

  // Accept the storage by const-reference to avoid unnecessary copies
  void write_color(color_storage const & image, std::string const & path, int width, int height);

}  // namespace render
#endif
