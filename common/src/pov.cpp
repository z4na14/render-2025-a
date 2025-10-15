#include "pov.hpp"
#include "config.hpp"

namespace render {

  std::array<double, 2> pov::origen_ventana() {

  }

  pov::pov(parse::config cfg) : vista{cfg.camera_position},
                                destino{cfg.camera_target},
                                norte{cfg.camera_north},
                                angulo{cfg.field_of_view},
                                tamanio_ventana{cfg.image_width, },
  }

}  // namespace render
