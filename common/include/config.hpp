#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdint>
#include <string>

#include "vector.hpp"


namespace parse {

  // Esto declara un tipo nuevo llamado parseparse::config.
  // Es un struct con todos los parametros especificados en config.txt
  struct config {
    int aspect_width  = 16;
    int aspect_length = 9;
    int image_width   = 1'920;
    double gamma      = 2.2;
    double inv_gamma  = 1.0 / gamma;

    render::vector camera_position{0.0, 0.0, -10.0};
    render::vector camera_target{0.0, 0.0, 0.0};
    render::vector camera_north{0.0, 1.0, 0.0};

    double field_of_view  = 90.0;
    int samples_per_pixel = 20;
    int max_depth         = 5;

    std::uint64_t material_rng_seed = 13;
    std::uint64_t ray_rng_seed      = 19;

    render::vector background_dark_color{0.25, 0.5, 1.0};
    render::vector background_light_color{1.0, 1.0, 1.0};
  };

  config parse_config_file(std::string const & filename);

}  // namespace parse

#endif
