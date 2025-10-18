#include <cstdlib>
#include <format>
#include <iostream>
#include <string>
#include <vector>

#include "config.hpp"
#include "logging.hpp"
#include "scenario.hpp"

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

  std::println(std::cout, "Starting SOA rendering");
  render::vector vec{1.0, 2.0, 3.0};
  std::println(std::cout, "Vector magnitude: {}", vec.magnitude());
}
