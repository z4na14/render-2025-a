#include "config_parser.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <cctype>
#include <algorithm>

namespace render {

// FUNCIONES AUXILIARES

//trim elimina espacios y tabs al principio de una linea. Devuelve el string sin nada de esto
static inline std::string trim(const std::string &s) {
    size_t a = 0;
    while (a < s.size() && std::isspace((unsigned char)s[a])) ++a;
    size_t b = s.size();
    while (b > a && std::isspace((unsigned char)s[b - 1])) --b;
    return s.substr(a, b - a);
}

//parse_int convierte el texto de un token en un int y lo guarda en out. Devuelve true si no hubo errores y llegó al final del token
static inline bool parse_int(const std::string &tok, int &out) {
    std::istringstream iss(tok);
    iss >> std::noskipws >> out;
    return !iss.fail() && iss.eof();
}

//parse_u64 convierte el texto de un token en un numero sin signo de 64 bits y lo guarda en out. Devuelve true si no hubo errores y llegó al final del token
static inline bool parse_u64(const std::string &tok, std::uint64_t &out) {
    std::istringstream iss(tok);
    iss >> std::noskipws >> out;
    return !iss.fail() && iss.eof();
}

//parse_int convierte el texto de un token en un double y lo guarda en out. Devuelve true si no hubo errores y llegó al final del token
static inline bool parse_double(const std::string &tok, double &out) {
    std::istringstream iss(tok);
    iss >> std::noskipws >> out;
    return !iss.fail() && iss.eof();
}



// FUNCIÓN PRINCIPAL
config parse_config_file(const std::string &filename) {
    std::ifstream ifs(filename);
    //Error si no se puede abrir el archivo
    if (!ifs) {
        throw std::runtime_error("Error: Cannot open configuration file: " + filename);
    }

    //Se inicializa cfg con los valores por defecto del archivo de configuración del motor
    config cfg;

    //Variable para guardar la linea y contador sobre la cual se está iterando
    std::string line;
    int line_number = 0;

    auto error_line = [&](const std::string &msg, const std::string &orig) {
        std::ostringstream oss;
        oss << msg << "\nLine: \"" << orig << "\"";
        throw std::runtime_error(oss.str());
    };

    while (std::getline(ifs, line)) {
        ++line_number;
        std::string orig = line;
        line = trim(line);
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string key;
        if (!(iss >> key)) continue;

        if (key.back() != ':') {
            throw std::runtime_error("Error: Unknown configuration key: [" + key + ":]");
        }

        std::vector<std::string> tokens;
        std::string t;
        while (iss >> t) tokens.push_back(t);

        auto extra_data_error = [&](const std::string &k, size_t n_expected) {
            if (tokens.size() > n_expected) {
                std::ostringstream oss;
                oss << "Error: Extra data after configuration value for key: [" << k << "]\n"
                    << "Extra: \"";
                for (size_t i = n_expected; i < tokens.size(); ++i) {
                    if (i > n_expected) oss << ' ';
                    oss << tokens[i];
                }
                oss << "\"\nLine: \"" << orig << "\"";
                throw std::runtime_error(oss.str());
            }
        };

        // casos de etiquetas
        if (key == "image_width:") {
            if (tokens.empty()) error_line("Error: Invalid value for key: [image_width:]", orig);
            extra_data_error("image_width:", 1);
            int w;
            if (!parse_int(tokens[0], w) || w <= 0)
                error_line("Error: Invalid value for key: [image_width:]", orig);
            cfg.image_width = w;
        }
        else if (key == "aspect_ratio:") {
            if (tokens.size() < 2)
                error_line("Error: Invalid value for key: [aspect_ratio:]", orig);
            extra_data_error("aspect_ratio:", 2);
            int aw, ah;
            if (!parse_int(tokens[0], aw) || !parse_int(tokens[1], ah) || aw <= 0 || ah <= 0)
                error_line("Error: Invalid value for key: [aspect_ratio:]", orig);
            cfg.aspect_w = aw;
            cfg.aspect_h = ah;
        }
        else if (key == "gamma:") {
            if (tokens.empty()) error_line("Error: Invalid value for key: [gamma:]", orig);
            extra_data_error("gamma:", 1);
            double g;
            if (!parse_double(tokens[0], g) || g <= 0.0)
                error_line("Error: Invalid value for key: [gamma:]", orig);
            cfg.gamma = g;
        }
        else if (key == "camera_position:" || key == "camera_target:" || key == "camera_north:") {
            if (tokens.size() < 3)
                error_line("Error: Invalid value for key: [" + key + "]", orig);
            extra_data_error(key, 3);
            double x, y, z;
            if (!parse_double(tokens[0], x) || !parse_double(tokens[1], y) || !parse_double(tokens[2], z))
                error_line("Error: Invalid value for key: [" + key + "]", orig);
            if (key == "camera_position:") cfg.camera_position = vector(x, y, z);
            else if (key == "camera_target:") cfg.camera_target = vector(x, y, z);
            else cfg.camera_north = vector(x, y, z);
        }
        else if (key == "field_of_view:") {
            if (tokens.empty()) error_line("Error: Invalid value for key: [field_of_view:]", orig);
            extra_data_error("field_of_view:", 1);
            double f;
            if (!parse_double(tokens[0], f) || f <= 0.0 || f >= 180.0)
                error_line("Error: Invalid value for key: [field_of_view:]", orig);
            cfg.field_of_view = f;
        }
        else if (key == "samples_per_pixel:") {
            if (tokens.empty()) error_line("Error: Invalid value for key: [samples_per_pixel:]", orig);
            extra_data_error("samples_per_pixel:", 1);
            int s;
            if (!parse_int(tokens[0], s) || s <= 0)
                error_line("Error: Invalid value for key: [samples_per_pixel:]", orig);
            cfg.samples_per_pixel = s;
        }
        else if (key == "max_depth:") {
            if (tokens.empty()) error_line("Error: Invalid value for key: [max_depth:]", orig);
            extra_data_error("max_depth:", 1);
            int d;
            if (!parse_int(tokens[0], d) || d <= 0)
                error_line("Error: Invalid value for key: [max_depth:]", orig);
            cfg.max_depth = d;
        }
        else if (key == "material_rng_seed:" || key == "ray_rng_seed:") {
            if (tokens.empty()) error_line("Error: Invalid value for key: [" + key + "]", orig);
            extra_data_error(key, 1);
            std::uint64_t s;
            if (!parse_u64(tokens[0], s) || s == 0)
                error_line("Error: Invalid value for key: [" + key + "]", orig);
            if (key == "material_rng_seed:") cfg.material_rng_seed = s;
            else cfg.ray_rng_seed = s;
        }
        else if (key == "background_dark_color:" || key == "background_light_color:") {
            if (tokens.size() < 3)
                error_line("Error: Invalid value for key: [" + key + "]", orig);
            extra_data_error(key, 3);
            double r, g, b;
            if (!parse_double(tokens[0], r) || !parse_double(tokens[1], g) || !parse_double(tokens[2], b))
                error_line("Error: Invalid value for key: [" + key + "]", orig);
            if (r < 0 || r > 1 || g < 0 || g > 1 || b < 0 || b > 1)
                error_line("Error: Invalid value for key: [" + key + "]", orig);
            if (key == "background_dark_color:")
                cfg.background_dark_color = vector(r, g, b);
            else
                cfg.background_light_color = vector(r, g, b);
        }
        else {
            throw std::runtime_error("Error: Unknown configuration key: [" + key + "]");
        }
    }

    return cfg;
}

}  // namespace render