#include <gtest/gtest.h>
#include <fstream>
#include <filesystem>
#include <string>
#include <stdexcept>

#include "config.hpp"

class ConfigParserTest : public testing::Test {
protected:
  std::string temp_filename;

  void SetUp() override {
    temp_filename = "test_config_temp.txt";
  }

  void TearDown() override {
    if (std::filesystem::exists(temp_filename)) {
      std::filesystem::remove(temp_filename);
    }
  }

  void write_config(std::string const& content) const {
    std::ofstream file(temp_filename);
    file << content;
    file.close();
  }
};

TEST_F(ConfigParserTest, DefaultValues) {
  write_config("");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_EQ(cfg.aspect_width, 16);
  EXPECT_EQ(cfg.aspect_length, 9);
  EXPECT_EQ(cfg.image_width, 1920);
  EXPECT_DOUBLE_EQ(cfg.gamma, 2.2);
  EXPECT_EQ(cfg.samples_per_pixel, 20);
  EXPECT_EQ(cfg.max_depth, 5);
}

TEST_F(ConfigParserTest, ParseImageWidth) {
  write_config("image_width: 1200\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_EQ(cfg.image_width, 1200);
}

TEST_F(ConfigParserTest, ParseAspectRatio) {
  write_config("aspect_ratio: 4 3\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_EQ(cfg.aspect_width, 4);
  EXPECT_EQ(cfg.aspect_length, 3);
}

TEST_F(ConfigParserTest, ParseGamma) {
  write_config("gamma: 2.5\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.gamma, 2.5);
}

TEST_F(ConfigParserTest, ParseCameraPosition) {
  write_config("camera_position: 13 2 3\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.camera_position.x, 13.0);
  EXPECT_DOUBLE_EQ(cfg.camera_position.y, 2.0);
  EXPECT_DOUBLE_EQ(cfg.camera_position.z, 3.0);
}

TEST_F(ConfigParserTest, ParseFieldOfView) {
  write_config("field_of_view: 20\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.field_of_view, 20.0);
}

TEST_F(ConfigParserTest, ParseSamplesPerPixel) {
  write_config("samples_per_pixel: 10\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_EQ(cfg.samples_per_pixel, 10);
}

TEST_F(ConfigParserTest, ParseMaxDepth) {
  write_config("max_depth: 7\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_EQ(cfg.max_depth, 7);
}

TEST_F(ConfigParserTest, ParseRngSeeds) {
  write_config("material_rng_seed: 45\nray_rng_seed: 133\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_EQ(cfg.material_rng_seed, 45UL);
  EXPECT_EQ(cfg.ray_rng_seed, 133UL);
}

TEST_F(ConfigParserTest, ParseBackgroundColors) {
  write_config("background_dark_color: 0.25 0.5 1\nbackground_light_color: 1 1 1\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.background_dark_color.x, 0.25);
  EXPECT_DOUBLE_EQ(cfg.background_dark_color.y, 0.5);
  EXPECT_DOUBLE_EQ(cfg.background_dark_color.z, 1.0);
  EXPECT_DOUBLE_EQ(cfg.background_light_color.x, 1.0);
}

TEST_F(ConfigParserTest, EmptyLinesIgnored) {
  write_config("\n\ngamma: 2.5\n\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.gamma, 2.5);
}

TEST_F(ConfigParserTest, WhitespaceHandling) {
  write_config("   gamma:   2.5   \n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.gamma, 2.5);
}

TEST_F(ConfigParserTest, DuplicateKeysLastWins) {
  write_config("gamma: 1.8\ngamma: 2.5\n");
  const parse::config cfg = parse::parse_config_file(temp_filename);

  EXPECT_DOUBLE_EQ(cfg.gamma, 2.5);
}

TEST_F(ConfigParserTest, InvalidKeyThrows) {
  write_config("invalid_key: 123\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, MissingColonThrows) {
  write_config("gamma 2.5\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, InvalidImageWidthThrows) {
  write_config("image_width: -100\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, InvalidGammaThrows) {
  write_config("gamma: -1.0\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, InvalidFieldOfViewThrows) {
  write_config("field_of_view: 200\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, ExtraDataThrows) {
  write_config("gamma: 2.1 2.2 99\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, InsufficientDataThrows) {
  write_config("camera_position: 500 500\n");
  EXPECT_THROW(parse::parse_config_file(temp_filename), std::runtime_error);
}

TEST_F(ConfigParserTest, NonexistentFileThrows) {
  EXPECT_THROW(parse::parse_config_file("nonexistent_file_xyz.txt"), std::runtime_error);
}
