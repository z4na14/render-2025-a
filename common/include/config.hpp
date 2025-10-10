#ifndef CONFIG_HPP
#define CONFIG_HPP

#include "vector.hpp"
#include <cstdint>

namespace render {

  // Esto declara un tipo nuevo llamado render::config.
  // Es un struct con todos los parametros especificados en config.txt
  struct config {
    int aspect_width  = 16;
    int aspect_length = 9;
    int image_width   = 1'920;
    double gamma      = 2.2;

    vector camera_position{0.0, 0.0, -10.0};
    vector camera_target{0.0, 0.0, 0.0};
    vector camera_north{0.0, 1.0, 0.0};

    double field_of_view  = 90.0;
    int samples_per_pixel = 20;
    int max_depth         = 5;

    std::uint64_t material_rng_seed = 13;
    std::uint64_t ray_rng_seed      = 19;

    vector background_dark_color{0.25, 0.5, 1.0};
    vector background_light_color{1.0, 1.0, 1.0};
  };

}  // namespace render

#endif
