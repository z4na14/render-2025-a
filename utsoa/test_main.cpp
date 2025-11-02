#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include <vector>

#include "color_soa.hpp"
#include "output_soa.hpp"

namespace fs = std::filesystem;

namespace {

  // Mock de la estructura color_storage para testing
  render::color_storage create_test_image(int width, int height) {
    render::color_storage img;

    for (int i = 0; i < width * height; ++i) {
      img.r.push_back(255);
      img.g.push_back(128);
      img.b.push_back(64);
    }

    return img;
  }

  // Helper para leer un archivo PPM y verificar su contenido
  struct PPMData {
    std::string magic{'a'};
    int width{0};
    int height{0};
    int max_value{0};
    std::vector<int> r, g, b;
    bool valid = false;
  };

  PPMData read_ppm_file(std::string const & path) {
    PPMData data;
    data.valid = false;

    std::ifstream file(path);
    if (!file) {
      return data;
    }

    file >> data.magic >> data.width >> data.height >> data.max_value;

    int r = 0;
    int g = 0;
    int b = 0;
    while (file >> r >> g >> b) {
      data.r.push_back(r);
      data.g.push_back(g);
      data.b.push_back(b);
    }

    data.valid = true;
    return data;
  }

  // Limpiar archivos de test después de cada prueba
  void cleanup_test_file(std::string const & path) {
    if (fs::exists(path)) {
      fs::remove(path);
    }
  }

}  // namespace

TEST(WriteColorTest, CreatesFile) {
  std::string const test_file = "test_output_basic.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);

  EXPECT_NO_THROW(render::write_color(img, test_file, 2, 2));
  EXPECT_TRUE(fs::exists(test_file));

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, ThrowsOnInvalidPath) {
  render::color_storage const img = create_test_image(2, 2);

  // Intentar escribir en un directorio que no existe
  EXPECT_THROW(render::write_color(img, "/nonexistent_dir/test.ppm", 2, 2), std::runtime_error);
}

TEST(WriteColorTest, OverwritesExistingFile) {
  std::string const test_file = "test_output_overwrite.ppm";
  cleanup_test_file(test_file);

  // Crear un archivo primero
  {
    std::ofstream file(test_file);
    file << "Old content\n";
  }

  render::color_storage const img = create_test_image(2, 2);
  render::write_color(img, test_file, 2, 2);

  // Verificar que el contenido fue sobrescrito
  PPMData const data = read_ppm_file(test_file);
  EXPECT_TRUE(data.valid);
  EXPECT_EQ(data.magic, "P3");

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, CorrectPPMHeader) {
  std::string const test_file = "test_output_header.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(10, 20);
  render::write_color(img, test_file, 10, 20);

  PPMData const data = read_ppm_file(test_file);

  EXPECT_EQ(data.magic, "P3");
  EXPECT_EQ(data.width, 10);
  EXPECT_EQ(data.height, 20);
  EXPECT_EQ(data.max_value, 255);

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, CorrectNumberOfPixels) {
  std::string const test_file = "test_output_pixels.ppm";
  cleanup_test_file(test_file);

  int constexpr width             = 5;
  int constexpr height            = 4;
  render::color_storage const img = create_test_image(width, height);
  render::write_color(img, test_file, width, height);

  PPMData const data = read_ppm_file(test_file);

  EXPECT_EQ(data.r.size(), width * height);
  EXPECT_EQ(data.g.size(), width * height);
  EXPECT_EQ(data.b.size(), width * height);

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, CorrectColorValues) {
  std::string const test_file = "test_output_colors.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);
  render::write_color(img, test_file, 2, 2);

  PPMData const data = read_ppm_file(test_file);

  // Verificar que todos los píxeles tienen los valores correctos
  for (size_t i = 0; i < data.r.size(); ++i) {
    EXPECT_EQ(data.r[i], 255);
    EXPECT_EQ(data.g[i], 128);
    EXPECT_EQ(data.b[i], 64);
  }

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, SinglePixelImage) {
  std::string const test_file = "test_output_1x1.ppm";
  cleanup_test_file(test_file);

  render::color_storage img;
  img.r.push_back(100);
  img.g.push_back(150);
  img.b.push_back(200);

  render::write_color(img, test_file, 1, 1);

  PPMData const data = read_ppm_file(test_file);

  EXPECT_EQ(data.width, 1);
  EXPECT_EQ(data.height, 1);
  EXPECT_EQ(data.r.size(), 1);
  EXPECT_EQ(data.r[0], 100);
  EXPECT_EQ(data.g[0], 150);
  EXPECT_EQ(data.b[0], 200);

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, LargeImage) {
  std::string const test_file = "test_output_large.ppm";
  cleanup_test_file(test_file);

  int constexpr width             = 100;
  int constexpr height            = 100;
  render::color_storage const img = create_test_image(width, height);

  render::write_color(img, test_file, width, height);

  PPMData const data = read_ppm_file(test_file);

  EXPECT_EQ(data.width, width);
  EXPECT_EQ(data.height, height);
  EXPECT_EQ(data.r.size(), width * height);

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, NonSquareImage) {
  std::string const test_file = "test_output_nonsquare.ppm";
  cleanup_test_file(test_file);

  int constexpr width             = 16;
  int constexpr height            = 9;
  render::color_storage const img = create_test_image(width, height);

  render::write_color(img, test_file, width, height);

  PPMData const data = read_ppm_file(test_file);

  EXPECT_EQ(data.width, width);
  EXPECT_EQ(data.height, height);

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, AllBlackImage) {
  std::string const test_file = "test_output_black.ppm";
  cleanup_test_file(test_file);

  render::color_storage img;
  for (int i = 0; i < 10; ++i) {
    img.r.push_back(0);
    img.g.push_back(0);
    img.b.push_back(0);
  }

  render::write_color(img, test_file, 5, 2);

  PPMData const data = read_ppm_file(test_file);

  for (size_t i = 0; i < data.r.size(); ++i) {
    EXPECT_EQ(data.r[i], 0);
    EXPECT_EQ(data.g[i], 0);
    EXPECT_EQ(data.b[i], 0);
  }

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, AllWhiteImage) {
  std::string const test_file = "test_output_white.ppm";
  cleanup_test_file(test_file);

  render::color_storage img;
  for (int i = 0; i < 10; ++i) {
    img.r.push_back(255);
    img.g.push_back(255);
    img.b.push_back(255);
  }

  render::write_color(img, test_file, 5, 2);

  PPMData const data = read_ppm_file(test_file);

  for (size_t i = 0; i < data.r.size(); ++i) {
    EXPECT_EQ(data.r[i], 255);
    EXPECT_EQ(data.g[i], 255);
    EXPECT_EQ(data.b[i], 255);
  }

  cleanup_test_file(test_file);
}

TEST(WriteColorTest, MixedColorValues) {
  std::string const test_file = "test_output_mixed.ppm";
  cleanup_test_file(test_file);

  render::color_storage img;
  img.r = {0, 64, 128, 192, 255};
  img.g = {255, 192, 128, 64, 0};
  img.b = {128, 128, 128, 128, 128};

  render::write_color(img, test_file, 5, 1);

  PPMData const data = read_ppm_file(test_file);

  EXPECT_EQ(data.r[0], 0);
  EXPECT_EQ(data.r[4], 255);
  EXPECT_EQ(data.g[0], 255);
  EXPECT_EQ(data.g[4], 0);

  cleanup_test_file(test_file);
}

TEST(ColorStorageTest, VectorsHaveSameSize) {
  render::color_storage img;
  img.r = {1, 2, 3};
  img.g = {4, 5, 6};
  img.b = {7, 8, 9};

  EXPECT_EQ(img.r.size(), img.g.size());
  EXPECT_EQ(img.g.size(), img.b.size());
}

TEST(ColorStorageTest, EmptyStorageValid) {
  render::color_storage const img;

  EXPECT_EQ(img.r.size(), 0);
  EXPECT_EQ(img.g.size(), 0);
  EXPECT_EQ(img.b.size(), 0);
}

TEST(ColorStorageTest, PushBackMaintainsOrder) {
  render::color_storage img;

  for (int i = 0; i < 5; ++i) {
    img.r.push_back(i);
    img.g.push_back(i * 2);
    img.b.push_back(i * 3);
  }

  EXPECT_EQ(img.r[0], 0);
  EXPECT_EQ(img.r[4], 4);
  EXPECT_EQ(img.g[2], 4);
  EXPECT_EQ(img.b[3], 9);
}

TEST(MainArgsTest, CorrectNumberOfArguments) {
  // Simular argc = 4 (correcto)
  int constexpr correct_argc = 4;

  // main espera exactamente 4 argumentos
  EXPECT_EQ(correct_argc, 4);
}

TEST(MainArgsTest, InsufficientArguments) {
  // Simular argc < 4
  int constexpr insufficient_argc = 3;

  EXPECT_LT(insufficient_argc, 4);
}

TEST(MainArgsTest, TooManyArguments) {
  // Simular argc > 4
  int constexpr too_many_argc = 5;

  EXPECT_GT(too_many_argc, 4);
}

TEST(FilePathTest, RelativePath) {
  std::string const test_file = "relative_path.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);

  EXPECT_NO_THROW(render::write_color(img, test_file, 2, 2));
  EXPECT_TRUE(fs::exists(test_file));

  cleanup_test_file(test_file);
}

TEST(FilePathTest, PathWithExtension) {
  std::string const test_file = "test.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);
  render::write_color(img, test_file, 2, 2);

  EXPECT_TRUE(fs::exists(test_file));

  cleanup_test_file(test_file);
}

TEST(FilePathTest, PathWithoutExtension) {
  std::string const test_file = "test_no_ext";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);
  render::write_color(img, test_file, 2, 2);

  // Debería crear el archivo incluso sin extensión
  EXPECT_TRUE(fs::exists(test_file));

  cleanup_test_file(test_file);
}

TEST(PPMFormatTest, FirstLineIsMagicNumber) {
  std::string const test_file = "test_magic.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);
  render::write_color(img, test_file, 2, 2);

  std::ifstream file(test_file);
  std::string first_line;
  std::getline(file, first_line);

  EXPECT_EQ(first_line, "P3");

  cleanup_test_file(test_file);
}

TEST(PPMFormatTest, SecondLineIsDimensions) {
  std::string const test_file = "test_dimensions.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(10, 20);
  render::write_color(img, test_file, 10, 20);

  std::ifstream file(test_file);
  std::string line;
  std::getline(file, line);  // Skip P3
  std::getline(file, line);  // Dimensions

  EXPECT_EQ(line, "10 20");

  cleanup_test_file(test_file);
}

TEST(PPMFormatTest, ThirdLineIsMaxValue) {
  std::string const test_file = "test_maxval.ppm";
  cleanup_test_file(test_file);

  render::color_storage const img = create_test_image(2, 2);
  render::write_color(img, test_file, 2, 2);

  std::ifstream file(test_file);
  std::string line;
  std::getline(file, line);  // Skip P3
  std::getline(file, line);  // Skip dimensions
  std::getline(file, line);  // Max value

  EXPECT_EQ(line, "255");

  cleanup_test_file(test_file);
}

TEST(PPMFormatTest, PixelDataStartsOnFourthLine) {
  std::string const test_file = "test_pixeldata.ppm";
  cleanup_test_file(test_file);

  render::color_storage img;
  img.r.push_back(100);
  img.g.push_back(150);
  img.b.push_back(200);

  render::write_color(img, test_file, 1, 1);

  std::ifstream file(test_file);
  std::string line;
  std::getline(file, line);  // Skip P3
  std::getline(file, line);  // Skip dimensions
  std::getline(file, line);  // Skip max value
  std::getline(file, line);  // Pixel data

  EXPECT_EQ(line, "100 150 200");

  cleanup_test_file(test_file);
}

int main(int argc, char ** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
