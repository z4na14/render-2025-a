#ifndef RENDER_PARSER_HPP
#define RENDER_PARSER_HPP

#include "config.hpp"
#include <string>

namespace render {

  // Lanza std::runtime_error si hay error en el formato
  config parse_config_file(std::string const & filename);

}  // namespace render

#endif
