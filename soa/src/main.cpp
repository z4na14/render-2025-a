#include <cstdlib>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "config.hpp"
#include "logging.hpp"
#include "scenario.hpp"
#include "ray_trace.hpp"
#include "color_soa.hpp"
#include "output_soa.hpp"
#include "pov.hpp"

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

  const render::pov pov{cfg};  // POV: Le sabes al POV
  render::calculate_colors(pov, cfg/*, scene*/);

  render::write_color(render::structure_soa, args.at(3),
    pov.tamanio_imagen.at(0), pov.tamanio_imagen.at(1));
}
