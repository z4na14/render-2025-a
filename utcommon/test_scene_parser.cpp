#include <gtest/gtest.h>
#include <filesystem>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cmath>

#include "scenario.hpp"

class SceneParserTest : public testing::Test {
protected:
  std::string temp_filename;

  void SetUp() override {
    temp_filename = "test_scene_temp.txt";
  }

  void TearDown() override {
    if (std::filesystem::exists(temp_filename)) {
      std::filesystem::remove(temp_filename);
    }
  }

  void write_scene(std::string const& content) const {
    std::ofstream file(temp_filename);
    file << content;
    file.close();
  }
};

TEST_F(SceneParserTest, EmptyScene) {
  write_scene("");
  const auto [spheres, cylinders, materials] = parse::parse_scenario(temp_filename);

  EXPECT_TRUE(materials.empty());
  EXPECT_TRUE(spheres.empty());
  EXPECT_TRUE(cylinders.empty());
}

TEST_F(SceneParserTest, ParseMatteMaterial) {
  write_scene("matte: mat1 0 0.8 0.8\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
  EXPECT_TRUE(scene.materials.contains("mat1"));

  auto const& mat = scene.materials.at("mat1");
  EXPECT_EQ(mat.type, "matte");
  EXPECT_EQ(mat.parameters.size(), 3);
  EXPECT_DOUBLE_EQ(mat.parameters[0], 0.0);
  EXPECT_DOUBLE_EQ(mat.parameters[1], 0.8);
  EXPECT_DOUBLE_EQ(mat.parameters[2], 0.8);
}

TEST_F(SceneParserTest, ParseMetalMaterial) {
  write_scene("metal: metal1 0 0.8 0 2.0\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
  EXPECT_TRUE(scene.materials.contains("metal1"));

  auto const& mat = scene.materials.at("metal1");
  EXPECT_EQ(mat.type, "metal");
  EXPECT_EQ(mat.parameters.size(), 4);
  EXPECT_DOUBLE_EQ(mat.parameters[0], 0.0);
  EXPECT_DOUBLE_EQ(mat.parameters[1], 0.8);
  EXPECT_DOUBLE_EQ(mat.parameters[2], 0.0);
  EXPECT_DOUBLE_EQ(mat.parameters[3], 2.0);
}

TEST_F(SceneParserTest, ParseRefractiveMaterial) {
  write_scene("refractive: ref99 1.3\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
  EXPECT_TRUE(scene.materials.contains("ref99"));

  auto const& mat = scene.materials.at("ref99");
  EXPECT_EQ(mat.type, "refractive");
  EXPECT_EQ(mat.parameters.size(), 1);
  EXPECT_DOUBLE_EQ(mat.parameters[0], 1.3);
}

TEST_F(SceneParserTest, ParseSphere) {
  write_scene("matte: mat1 0 0.8 0.8\nsphere: 0 0 0 0.65 mat1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.spheres.size(), 1);

  auto const& sphere = scene.spheres[0];
  EXPECT_DOUBLE_EQ(sphere.coordinates.x, 0.0);
  EXPECT_DOUBLE_EQ(sphere.coordinates.y, 0.0);
  EXPECT_DOUBLE_EQ(sphere.coordinates.z, 0.0);
  EXPECT_DOUBLE_EQ(sphere.r, 0.65);
}

TEST_F(SceneParserTest, ParseCylinder) {
  write_scene("metal: metal1 0 0.8 0 2.0\ncylinder: 0 0 0 0.5 20 10 -5 metal1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.cylinders.size(), 1);

  auto const& cylinder = scene.cylinders[0];
  EXPECT_DOUBLE_EQ(cylinder.coordinates.x, 0.0);
  EXPECT_DOUBLE_EQ(cylinder.coordinates.y, 0.0);
  EXPECT_DOUBLE_EQ(cylinder.coordinates.z, 0.0);
  EXPECT_DOUBLE_EQ(cylinder.r, 0.5);
  EXPECT_DOUBLE_EQ(cylinder.direction.x, 20.0);
  EXPECT_DOUBLE_EQ(cylinder.direction.y, 10.0);
  EXPECT_DOUBLE_EQ(cylinder.direction.z, -5.0);
}

TEST_F(SceneParserTest, ParseMultipleMaterials) {
  write_scene("matte: mat1 0 0.8 0.8\nmetal: metal1 0 0.8 0 2.0\nrefractive: ref99 1.3\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 3);
  EXPECT_TRUE(scene.materials.contains("mat1"));
  EXPECT_TRUE(scene.materials.contains("metal1"));
  EXPECT_TRUE(scene.materials.contains("ref99"));
}

TEST_F(SceneParserTest, ParseMultipleObjects) {
  write_scene("matte: mat1 0 0.8 0.8\n"
              "sphere: 0 0 0 0.65 mat1\n"
              "sphere: 1 1 1 0.5 mat1\n"
              "cylinder: 0 0 0 0.5 20 10 -5 mat1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.spheres.size(), 2);
  EXPECT_EQ(scene.cylinders.size(), 1);
}

TEST_F(SceneParserTest, CompleteScene) {
  write_scene("matte: mat1 0 0.8 0.8\n"
              "metal: metal1 0 0.8 0 2.0\n"
              "refractive: ref99 1.3\n"
              "sphere: 0 0 0 0.65 mat1\n"
              "cylinder: 0 0 0 0.5 20 10 -5 metal1\n");
  const auto [spheres, cylinders, materials] = parse::parse_scenario(temp_filename);

  EXPECT_EQ(materials.size(), 3);
  EXPECT_EQ(spheres.size(), 1);
  EXPECT_EQ(cylinders.size(), 1);
}

TEST_F(SceneParserTest, EmptyLinesIgnored) {
  write_scene("\n\nmatte: mat1 0 0.8 0.8\n\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
}

TEST_F(SceneParserTest, WhitespaceOnlyLinesIgnored) {
  write_scene("   \t  \n matte: mat1 0 0.8 0.8\n   \t  \n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
}

TEST_F(SceneParserTest, DuplicateMaterialThrows) {
  write_scene("matte: mat1 0 0.8 0.8\nmatte: mat1 0.5 0.5 0.5\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, UndefinedMaterialThrows) {
  write_scene("sphere: 0 0 0 0.65 mat_undefined\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, UnknownEntityThrows) {
  write_scene("triangle: 0 0 0 1 1 1 2 2 2\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, MissingColonThrows) {
  write_scene("matte mat1 0 0.8 0.8\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, InsufficientMaterialParametersThrows) {
  write_scene("matte: mat1 0 0.8\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, ExcessiveMaterialParametersThrows) {
  write_scene("matte: mat1 0 0.8 0.8 0.5\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, InsufficientSphereParametersThrows) {
  write_scene("matte: mat1 0 0.8 0.8\nsphere: 0 0 0 mat1\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, ExcessiveSphereParametersThrows) {
  write_scene("matte: mat1 0 0.8 0.8\nsphere: 0 0 0 0.65 mat1 3\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, InvalidSphereParametersThrows) {
  write_scene("matte: mat1 0 0.8 0.8\nsphere: 0 0 0 a mat1\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::invalid_argument);
}

TEST_F(SceneParserTest, InsufficientCylinderParametersThrows) {
  write_scene("metal: metal1 0 0.8 0 2.0\ncylinder: 0 0 0 0.5 20 metal1\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, ExcessiveCylinderParametersThrows) {
  write_scene("metal: metal1 0 0.8 0 2.0\ncylinder: 0 0 0 0.5 20 10 -5 metal1 999\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, InvalidCylinderParametersThrows) {
  write_scene("metal: metal1 0 0.8 0 2.0\ncylinder: 0 0 0 0.5 abc 10 -5 metal1\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, NonexistentFileThrows) {
  EXPECT_THROW(parse::parse_scenario("nonexistent_scene_xyz.txt"), std::runtime_error);
}

TEST_F(SceneParserTest, MaterialBeforeObjectRequired) {
  // El material debe estar definido antes del objeto
  write_scene("sphere: 0 0 0 0.65 mat1\nmatte: mat1 0 0.8 0.8\n");
  EXPECT_THROW(parse::parse_scenario(temp_filename), std::runtime_error);
}

TEST_F(SceneParserTest, MultipleObjectsSameMaterial) {
  write_scene("matte: mat1 0 0.8 0.8\n"
              "sphere: 0 0 0 0.5 mat1\n"
              "sphere: 1 1 1 0.3 mat1\n"
              "cylinder: 2 2 2 0.4 1 0 0 mat1\n");
  const auto [spheres, cylinders, materials] = parse::parse_scenario(temp_filename);

  EXPECT_EQ(materials.size(), 1);
  EXPECT_EQ(spheres.size(), 2);
  EXPECT_EQ(cylinders.size(), 1);
}

TEST_F(SceneParserTest, NegativeValuesAccepted) {
  write_scene("matte: mat1 0 0.8 0.8\n"
              "sphere: -1 -2 -3 0.5 mat1\n"
              "cylinder: -1 -1 -1 0.5 -10 -20 -30 mat1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.spheres.size(), 1);
  EXPECT_EQ(scene.cylinders.size(), 1);

  EXPECT_DOUBLE_EQ(scene.spheres[0].coordinates.x, -1.0);
  EXPECT_DOUBLE_EQ(scene.cylinders[0].direction.x, -10.0);
}

TEST_F(SceneParserTest, FloatingPointValuesAccepted) {
  write_scene("matte: mat1 0.1 0.8 0.8\n"
              "sphere: 1.5 2.3 3.7 0.65 mat1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.spheres.size(), 1);
  EXPECT_DOUBLE_EQ(scene.spheres[0].coordinates.x, 1.5);
  EXPECT_DOUBLE_EQ(scene.spheres[0].coordinates.y, 2.3);
  EXPECT_DOUBLE_EQ(scene.spheres[0].coordinates.z, 3.7);
}

TEST_F(SceneParserTest, TrailingWhitespaceHandled) {
  write_scene("matte: mat1 0 0.8 0.8    \n"
              "sphere: 0 0 0 0.65 mat1   \t \n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
  EXPECT_EQ(scene.spheres.size(), 1);
}

TEST_F(SceneParserTest, LeadingWhitespaceHandled) {
  write_scene("   matte: mat1 0 0.8 0.8\n"
              " \t sphere: 0 0 0 0.65 mat1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 1);
  EXPECT_EQ(scene.spheres.size(), 1);
}

TEST_F(SceneParserTest, MixedMaterialTypes) {
  write_scene("matte: m1 0.5 0.5 0.5\n"
              "metal: m2 0.8 0.8 0.8 1.5\n"
              "refractive: m3 1.5\n"
              "sphere: 0 0 0 1 m1\n"
              "sphere: 1 0 0 1 m2\n"
              "sphere: 2 0 0 1 m3\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.materials.size(), 3);
  EXPECT_EQ(scene.spheres.size(), 3);
}

TEST_F(SceneParserTest, LargeNumbersAccepted) {
  write_scene("matte: mat1 0 0.8 0.8\n"
              "sphere: 1000 2000 3000 500 mat1\n"
              "cylinder: 0 0 0 100 5000 6000 7000 mat1\n");
  const parse::scene_context scene = parse::parse_scenario(temp_filename);

  EXPECT_EQ(scene.spheres.size(), 1);
  EXPECT_EQ(scene.cylinders.size(), 1);
  EXPECT_DOUBLE_EQ(scene.spheres[0].coordinates.x, 1000.0);
  EXPECT_DOUBLE_EQ(scene.cylinders[0].direction.x, 5000.0);
}

TEST_F(SceneParserTest, ZeroValuesAccepted) {
  write_scene("matte: mat1 0 0 0\n"
              "sphere: 0 0 0 0.5 mat1\n"
              "cylinder: 0 0 0 0.5 0 0 0 mat1\n");
  const auto [spheres, cylinders, materials] = parse::parse_scenario(temp_filename);

  EXPECT_EQ(materials.size(), 1);
  EXPECT_EQ(spheres.size(), 1);
  EXPECT_EQ(cylinders.size(), 1);
}
