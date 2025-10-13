#ifndef OUTPUT_AOS_HPP
#define OUTPUT_AOS_HPP

#include <string>

#include "color.hpp"


namespace render {

  void output_image(std::vector<color_storage> const & storage,
    std::string const & path);

}
#endif
