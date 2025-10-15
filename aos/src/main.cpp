#include <iostream>
#include <string>
#include <format>
#include <vector>

#include "config.hpp"
#include "logging.hpp"
#include "scenario.hpp"
#include "pov.hpp"
#include "output.hpp"


int main(const int argc, const char *argv[]) {
  if (argc != 4) {
    util::log(std::cerr, std::format("Incorrect number of arguments: {}\n\t./aos config_file scene_file output_file", argc - 1));
    std::exit(EXIT_FAILURE);
  }

  const std::vector<std::string> args{argv, argv + argc};
  util::log(std::cout, std::format("Inputted files:\n\t{0}\n\t{1}\n\t{2}", args.at(1), args.at(2), args.at(3)));

  const parse::config cfg = parse::parse_config_file(args.at(1));
  const parse::scene_context scene = parse::parse_scenario(args.at(2));

  render::pov pov {cfg, scene}; // POV: Le sabes al POV
  render::calculate_colors(pov, scene);

  // TODO: Por aqui hay weas que no se pasan por referencia constante
  render::output_image(render::vector_aos, args.at(3));
}
