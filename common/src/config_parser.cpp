#include "../include/config_parser.hpp"
#include "/workspace/common/include/debug/logging.hpp"
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace render {

  // FUNCIONES AUXILIARES

  namespace {

    // trim elimina espacios y tabs al principio de una linea. Devuelve el string sin nada de esto
    inline std::string trim(std::string const & s) {
      size_t a = 0;
      while (a < s.size() and (std::isspace((unsigned char) s[a]) != 0)) {
        ++a;
      }
      size_t b = s.size();
      while (b > a and (std::isspace((unsigned char) s[b - 1]) != 0)) {
        --b;
      }
      return s.substr(a, b - a);
    }

    // parse_int convierte el texto de un token en un int y lo guarda en out
    // Devuelve true si no hubo errores y llegó al final del token
    inline bool parse_int(std::string const & tok, int & out) {
      std::istringstream iss(tok);
      iss >> std::noskipws >> out;
      return !iss.fail() and iss.eof();
    }

    // parse_u64 convierte el texto de un token en un unsigned de 64 bits y lo guarda en out
    // Devuelve true si no hubo errores y llegó al final del token
    inline bool parse_u64(std::string const & tok, std::uint64_t & out) {
      std::istringstream iss(tok);
      iss >> std::noskipws >> out;
      return !iss.fail() and iss.eof();
    }

    // parse_int convierte el texto de un token en un double y lo guarda en out
    // Devuelve true si no hubo errores y llegó al final del token
    inline bool parse_double(std::string const & tok, double & out) {
      std::istringstream iss(tok);
      iss >> std::noskipws >> out;
      return !iss.fail() and iss.eof();
    }

    // Comprueba si hay datos extra en una linea
    void check_extra_data(std::string const & key, std::vector<std::string> const & tokens,
                          size_t n_expected, std::string const & orig) {
      if (tokens.size() > n_expected) {
        std::ostringstream oss;
        oss << "Error: Extra data after configuration value for key: [" << key << "]\nLine: \""
            << orig << "\"";
        throw std::runtime_error(oss.str());
      }
    }

    // FUNCIONES PARA PARSEAR CADA UNO DE LOS PARAMETROS

    // Parsea la anchura de la imagen
    void parse_image_width(std::vector<std::string> const & tokens, config & cfg,
                           std::string const & orig) {
      if (tokens.empty()) {
        util::log(std::cerr, "Error: Missing value for key: [image_width:]");
        throw std::runtime_error("Invalid image_width parameter");
      }
      check_extra_data("image_width:", tokens, 1, orig);
      int w = 0;
      if (!parse_int(tokens[0], w) or w <= 0) {
        util::log(std::cerr, "Error: Invalid value for key: [image_width:]");
        throw std::runtime_error("Invalid image_width parameter");
      }
      cfg.image_width = w;
    }

    // Parsea la relación de apecto
    void parse_aspect_ratio(std::vector<std::string> const & tokens, config & cfg,
                            std::string const & orig) {
      if (tokens.size() < 2) {
        util::log(std::cerr, "Error: Missing values for key: [aspect_ratio:]");
        throw std::runtime_error("Invalid aspect_ratio parameters");
      }
      check_extra_data("aspect_ratio:", tokens, 2, orig);
      int aw = 0, ah = 0;
      if (!parse_int(tokens[0], aw) or !parse_int(tokens[1], ah) or aw <= 0 or ah <= 0) {
        util::log(std::cerr, "Error: Invalid values for key: [aspect_ratio:]");
        throw std::runtime_error("Invalid aspect_ratio parameters");
      }
      cfg.aspect_width  = aw;
      cfg.aspect_length = ah;
    }

    // Parsea el parámetro gamma
    void parse_gamma(std::vector<std::string> const & tokens, config & cfg,
                     std::string const & orig) {
      if (tokens.empty()) {
        util::log(std::cerr, "Error: Missing value for key: [gamma:]");
        throw std::runtime_error("Invalid gamma parameter");
      }
      check_extra_data("gamma:", tokens, 1, orig);
      double g = NAN;
      if (!parse_double(tokens[0], g) or g <= 0.0) {
        util::log(std::cerr, "Error: Invalid gamma value");
        throw std::runtime_error("Invalid gamma parameter");
      }
      cfg.gamma = g;
    }

    // Parsea los parametros de la cámara (position, target y north)
    void parse_vector3(std::string const & key, std::vector<std::string> const & tokens,
                       config & cfg, std::string const & orig) {
      if (tokens.size() < 3) {
        util::log(std::cerr, "Error: Invalid number of values for key: [" + key + "]");
        throw std::runtime_error("Invalid vector parameter");
      }
      check_extra_data(key, tokens, 3, orig);
      double x = NAN, y = NAN, z = NAN;
      if (!parse_double(tokens[0], x) or !parse_double(tokens[1], y) or !parse_double(tokens[2], z))
      {
        util::log(std::cerr, "Error: Invalid vector format for key: [" + key + "]");
        throw std::runtime_error("Invalid vector parameter");
      }

      if (key == "camera_position:") {
        cfg.camera_position = vector(x, y, z);
      } else if (key == "camera_target:") {
        cfg.camera_target = vector(x, y, z);
      } else {
        cfg.camera_north = vector(x, y, z);
      }
    }

    // Parsea el ángulo del campo de visión
    void parse_field_of_view(std::vector<std::string> const & tokens, config & cfg,
                             std::string const & orig) {
      if (tokens.empty()) {
        util::log(std::cerr, "Error: Missing value for key: [field_of_view:]");
        throw std::runtime_error("Invalid field_of_view parameter");
      }
      check_extra_data("field_of_view:", tokens, 1, orig);
      double f = NAN;
      if (!parse_double(tokens[0], f) or f <= 0.0 or f >= 180.0) {
        util::log(std::cerr, "Error: Invalid field_of_view value");
        throw std::runtime_error("Invalid field_of_view parameter");
      }
      cfg.field_of_view = f;
    }

    // Parsea las muestra por pixel
    void parse_samples_per_pixel(std::vector<std::string> const & tokens, config & cfg,
                                 std::string const & orig) {
      if (tokens.empty()) {
        util::log(std::cerr, "Error: Missing value for key: [samples_per_pixel:]");
        throw std::runtime_error("Invalid samples_per_pixel parameter");
      }
      check_extra_data("samples_per_pixel:", tokens, 1, orig);
      int s = 0;
      if (!parse_int(tokens[0], s) or s <= 0) {
        util::log(std::cerr, "Error: Invalid samples_per_pixel value");
        throw std::runtime_error("Invalid samples_per_pixel parameter");
      }
      cfg.samples_per_pixel = s;
    }

    // Parsea la profundidad máxima
    void parse_max_depth(std::vector<std::string> const & tokens, config & cfg,
                         std::string const & orig) {
      if (tokens.empty()) {
        util::log(std::cerr, "Error: Missing value for key: [max_depth:]");
        throw std::runtime_error("Invalid max_depth parameter");
      }
      check_extra_data("max_depth:", tokens, 1, orig);
      int d = 0;
      if (!parse_int(tokens[0], d) or d <= 0) {
        util::log(std::cerr, "Error: Invalid max_depth value");
        throw std::runtime_error("Invalid max_depth parameter");
      }
      cfg.max_depth = d;
    }

    // Parsea las semillas para materiales y para rayos
    void parse_rng_seed(std::string const & key, std::vector<std::string> const & tokens,
                        config & cfg, std::string const & orig) {
      if (tokens.empty()) {
        util::log(std::cerr, "Error: Missing value for key: [" + key + "]");
        throw std::runtime_error("Invalid rng_seed parameter");
      }
      check_extra_data(key, tokens, 1, orig);
      std::uint64_t s = 0;
      if (!parse_u64(tokens[0], s) or s == 0) {
        util::log(std::cerr, "Error: Invalid numeric value for key: [" + key + "]");
        throw std::runtime_error("Invalid rng_seed parameter");
      }
      if (key == "material_rng_seed:") {
        cfg.material_rng_seed = s;
      } else {
        cfg.ray_rng_seed = s;
      }
    }

    // Parsea los colores más claros y oscuros del fondo
    void parse_background_color(std::string const & key, std::vector<std::string> const & tokens,
                                config & cfg, std::string const & orig) {
      if (tokens.size() < 3) {
        util::log(std::cerr, "Error: Missing or incomplete values for key: [" + key + "]");
        throw std::runtime_error("Invalid background color parameter");
      }
      check_extra_data(key, tokens, 3, orig);
      double r = NAN, g = NAN, b = NAN;
      if (!parse_double(tokens[0], r) or !parse_double(tokens[1], g) or !parse_double(tokens[2], b))
      {
        util::log(std::cerr, "Error: Invalid numeric values for key: [" + key + "]");
        throw std::runtime_error("Invalid background color parameter");
      }
      if (r < 0 or r > 1 or g < 0 or g > 1 or b < 0 or b > 1) {
        util::log(std::cerr, "Error: Color values for key [" + key + "] must be in [0,1]");
        throw std::runtime_error("Invalid background color range");
      }
      if (key == "background_dark_color:") {
        cfg.background_dark_color = vector(r, g, b);
      } else {
        cfg.background_light_color = vector(r, g, b);
      }
    }

    // FUNCIÓN PARA PROCESAR CADA LINEA

    void process_line(std::string const & line_in, config & cfg) {
      std::string line = trim(line_in);
      if (line.empty()) {
        return;
      }

      std::istringstream iss(line);
      std::string key;
      if (!(iss >> key)) {
        return;
      }

      if (key.back() != ':') {
        util::log(std::cerr, "Error: Invalid configuration key format: [" + key + "]");
        throw std::runtime_error("Invalid configuration key");
      }

      std::vector<std::string> tokens;
      std::string t;
      while (iss >> t) {
        tokens.push_back(t);
      }

      if (key == "image_width:") {
        parse_image_width(tokens, cfg, line_in);
      } else if (key == "aspect_ratio:") {
        parse_aspect_ratio(tokens, cfg, line_in);
      } else if (key == "gamma:") {
        parse_gamma(tokens, cfg, line_in);
      } else if (key == "camera_position:" or key == "camera_target:" or key == "camera_north:") {
        parse_vector3(key, tokens, cfg, line_in);
      } else if (key == "field_of_view:") {
        parse_field_of_view(tokens, cfg, line_in);
      } else if (key == "samples_per_pixel:") {
        parse_samples_per_pixel(tokens, cfg, line_in);
      } else if (key == "max_depth:") {
        parse_max_depth(tokens, cfg, line_in);
      } else if (key == "material_rng_seed:" or key == "ray_rng_seed:") {
        parse_rng_seed(key, tokens, cfg, line_in);
      } else if (key == "background_dark_color:" or key == "background_light_color:") {
        parse_background_color(key, tokens, cfg, line_in);
      } else {
        util::log(std::cerr, "Error: Unknown configuration key: [" + key + "]");
        throw std::runtime_error("Unknown configuration key");
      }
    }

    // FUNCIÓN PRINCIPAL
    config parse_config_file(std::string const & filename) {
      std::ifstream ifs(filename);
      if (!ifs) {
        util::log(std::cerr, "Error: Cannot open configuration file: " + filename);
        throw std::runtime_error("Cannot open configuration file");
      }

      config cfg;
      std::string line;
      int line_number = 0;

      while (std::getline(ifs, line)) {
        ++line_number;
        process_line(line, cfg);
      }
      return cfg;
    }

  }  // namespace
}  // namespace render
