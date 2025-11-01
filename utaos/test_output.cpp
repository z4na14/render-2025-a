#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>

#include "color_aos.hpp"
#include "output_aos.hpp"

class OutputAOSTest : public ::testing::Test {
protected:
    std::string temp_filename;

    void SetUp() override {
        temp_filename = "test_output.ppm";
    }

    void TearDown() override {
        if (std::filesystem::exists(temp_filename)) {
            std::filesystem::remove(temp_filename);
        }
    }

    static std::string read_line(std::ifstream& file) {
        std::string line;
        std::getline(file, line);
        return line;
    }
};

TEST_F(OutputAOSTest, WritesCorrectPPMHeader) {
    constexpr std::vector<render::color_storage> empty_image;
    constexpr int width = 800;
    constexpr int height = 600;

    // Ejecutar la función
    render::write_color(empty_image, temp_filename, width, height);

    // Leer el archivo para verificar
    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    EXPECT_EQ(read_line(input_file), "P3");
    EXPECT_EQ(read_line(input_file), "800 600");
    EXPECT_EQ(read_line(input_file), "255");
}

TEST_F(OutputAOSTest, WritesCorrectPixelData) {
    std::vector<render::color_storage> image;
    image.push_back({255, 0, 0});
    image.push_back({0, 0, 255});

    constexpr int width = 2;
    constexpr int height = 1;

    render::write_color(image, temp_filename, width, height);

    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    read_line(input_file);
    read_line(input_file);
    read_line(input_file);

    EXPECT_EQ(read_line(input_file), "255 0 0");
    EXPECT_EQ(read_line(input_file), "0 0 255");

    EXPECT_TRUE(input_file.eof() or read_line(input_file).empty());
}

TEST_F(OutputAOSTest, ThrowsOnInvalidPath) {
    constexpr std::vector<render::color_storage> empty_image;
    const std::string invalid_path = "/directorio_imposible_12345/output.ppm";

    EXPECT_THROW({
        render::write_color(empty_image, invalid_path, 10, 10);
    }, std::runtime_error);
}

TEST_F(OutputAOSTest, WritesOnePixelImage) {
    // Prueba el caso más simple: 1x1
    std::vector<render::color_storage> image;
    image.push_back({123, 45, 67});

    constexpr int width = 1;
    constexpr int height = 1;

    render::write_color(image, temp_filename, width, height);

    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    EXPECT_EQ(read_line(input_file), "P3");
    EXPECT_EQ(read_line(input_file), "1 1");
    EXPECT_EQ(read_line(input_file), "255");
    EXPECT_EQ(read_line(input_file), "123 45 67");
}

TEST_F(OutputAOSTest, HandlesZeroDimensions) {
    constexpr std::vector<render::color_storage> empty_image;
    constexpr int width = 0;
    constexpr int height = 0;

    render::write_color(empty_image, temp_filename, width, height);

    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    EXPECT_EQ(read_line(input_file), "P3");
    EXPECT_EQ(read_line(input_file), "0 0");
    EXPECT_EQ(read_line(input_file), "255");

    EXPECT_EQ(read_line(input_file), "");
}

TEST_F(OutputAOSTest, HandlesDataMismatchTooFewPixels) {
    std::vector<render::color_storage> image;
    image.push_back({1, 2, 3});

    constexpr int width = 2;
    constexpr int height = 2;

    render::write_color(image, temp_filename, width, height);

    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    read_line(input_file);
    read_line(input_file);
    read_line(input_file);

    EXPECT_EQ(read_line(input_file), "1 2 3");
    EXPECT_EQ(read_line(input_file), "");
}

TEST_F(OutputAOSTest, HandlesDataMismatchTooManyPixels) {
    // ¿Qué pasa si width*height es 1, pero proveemos 3 píxeles?
    // Tu función debería escribir los 3 píxeles, aunque el encabezado
    // solo "prometa" 1. Esto es un comportamiento esperado.
    std::vector<render::color_storage> image;
    image.push_back({1, 1, 1});
    image.push_back({2, 2, 2});
    image.push_back({3, 3, 3});

    constexpr int width = 1; // Espera 1x1 = 1 píxel
    constexpr int height = 1;

    render::write_color(image, temp_filename, width, height);

    // Verificar
    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    // Saltar encabezado
    read_line(input_file);
    read_line(input_file); // "1 1"
    read_line(input_file);

    // Debería escribir los 3 píxeles
    EXPECT_EQ(read_line(input_file), "1 1 1");
    EXPECT_EQ(read_line(input_file), "2 2 2");
    EXPECT_EQ(read_line(input_file), "3 3 3");
}

TEST_F(OutputAOSTest, WritesPixelValuesOutsideStandardRange) {
    // Tu 'save_color' trunca a 'int', pero ¿qué pasa si el int es > 255?
    // La función 'write_color' no debe clamping, solo escribe lo que hay.
    std::vector<render::color_storage> image;
    image.push_back({500, -10, 999}); // Valores inválidos para PPM

    constexpr int width = 1;
    constexpr int height = 1;

    render::write_color(image, temp_filename, width, height);

    // Verificar
    std::ifstream input_file(temp_filename);
    ASSERT_TRUE(input_file.is_open());

    // Saltar encabezado
    read_line(input_file);
    read_line(input_file);
    read_line(input_file);

    // 'write_color' simplemente escribe los valores int,
    // aunque un visor PPM no sepa qué hacer con ellos.
    EXPECT_EQ(read_line(input_file), "500 -10 999");
}

TEST_F(OutputAOSTest, ThrowsOnEmptyPath) {
    // Probar con un nombre de archivo vacío
    constexpr std::vector<render::color_storage> empty_image;

    EXPECT_THROW({
        render::write_color(empty_image, "", 10, 10);
    }, std::runtime_error);
}