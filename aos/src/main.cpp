#include <cstdlib>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "config.hpp"
#include "logging.hpp"
#include "output_aos.hpp"
#include "pov.hpp"
#include "scenario.hpp"
#include "color_aos.hpp"


int main(int const argc, char const * argv[]) {
  if (argc != 4) {
    util::log(
        std::cerr,
        std::format("Incorrect number of arguments: {}\n\t./aos config_file scene_file output_file",
                    argc - 1));
    std::exit(EXIT_FAILURE);
  }

  std::vector<std::string> const args{argv, argv + argc};
  util::log(std::cout, std::format("Inputted files:\n\t{0}\n\t{1}\n\t{2}", args.at(1), args.at(2),
                                   args.at(3)));

  parse::config const cfg          = parse::parse_config_file(args.at(1));
  parse::scene_context const scene = parse::parse_scenario(args.at(2));

  const render::pov pov{cfg, scene};  // POV: Le sabes al POV
  render::calculate_colors(pov, scene, cfg);

  // TODO: Por aqui hay weas que no se pasan por referencia constante
  render::write_color(render::vector_aos, args.at(3),
    pov.tamanio_imagen.at(0), pov.tamanio_imagen.at(1));
}
