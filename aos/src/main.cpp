#include <cstdlib>
#include <format>
#include <iostream>
#include <string>
#include <vector>
#include <exception>

#include "config.hpp"
#include "logging.hpp"
#include "output_aos.hpp"
#include "pov.hpp"
#include "scenario.hpp"
#include "ray_trace.hpp"
#include "color_aos.hpp"


int main(int const argc, char const * argv[])
try {
  if (argc != 4) {
    util::log(
        std::cerr,
        std::format("Incorrect number of arguments: {}\n\t./aos config_file scene_file output_file",
                    argc - 1));
    std::exit(EXIT_FAILURE);
  }

  auto args = std::span(argv, static_cast<size_t>(argc));

  util::log(std::cout, std::format("Inputted files:\n\t{0}\n\t{1}\n\t{2}", args[1], args[2],
                                   args[3]));

  parse::config const cfg          = parse::parse_config_file(args[1]);
  parse::scene_context const scene = parse::parse_scenario(args[2]);

  const render::pov pov{cfg};  // POV: Le sabes al POV
  render::ray_trace(pov, cfg, scene);

  render::write_color(render::vector_aos, args[3],
    pov.tamanio_imagen.at(0), pov.tamanio_imagen.at(1));
}

catch (std::exception const & e) {
  util::log(std::cerr, std::format("Exception in main: {}", e.what()));
}