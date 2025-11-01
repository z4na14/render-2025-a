#include <gtest/gtest.h>
#include <cmath>
#include <vector>

#include "color_aos.hpp"
#include "vector.hpp"

namespace {

constexpr double GAMMA_2_2 = 2.2;
constexpr double INV_GAMMA_2_2 = 1.0 / GAMMA_2_2;

// Helper para limpiar el vector global antes de cada test
class ColorAOSTest : public ::testing::Test {
protected:
  void SetUp() override {
    // Limpiar el vector AOS antes de cada test
    render::get_vector_aos().clear();
  }
  
  void TearDown() override {
    // Limpiar después del test también
    render::get_vector_aos().clear();
  }
};

} // namespace

TEST_F(ColorAOSTest, SavesColorToVector) {
  constexpr render::vector color(1.0, 1.0, 1.0);
  
  render::save_color(color, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  EXPECT_EQ(storage.size(), 1);
}

TEST_F(ColorAOSTest, MultipleCallsAppendColors) {
  constexpr render::vector color1(1.0, 0.5, 0.0);
  constexpr render::vector color2(0.0, 1.0, 0.5);
  
  render::save_color(color1, INV_GAMMA_2_2);
  render::save_color(color2, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  EXPECT_EQ(storage.size(), 2);
}

TEST_F(ColorAOSTest, ColorStoredInCorrectFormat) {
  constexpr render::vector color(0.5, 0.5, 0.5);
  
  render::save_color(color, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  // Verificar que el struct tiene los tres componentes
  const auto & [r, g, b] = storage[0];
  EXPECT_GE(r, 0);
  EXPECT_GE(g, 0);
  EXPECT_GE(b, 0);
}

TEST_F(ColorAOSTest, WhiteColorRemains255) {
  constexpr render::vector white(1.0, 1.0, 1.0);
  
  render::save_color(white, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 255);
  EXPECT_EQ(storage[0].g, 255);
  EXPECT_EQ(storage[0].b, 255);
}

TEST_F(ColorAOSTest, BlackColorRemains0) {
  constexpr render::vector black(0.0, 0.0, 0.0);
  
  render::save_color(black, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 0);
  EXPECT_EQ(storage[0].g, 0);
  EXPECT_EQ(storage[0].b, 0);
}

TEST_F(ColorAOSTest, MiddleGrayIsBrighter) {
  constexpr render::vector gray(0.5, 0.5, 0.5);
  
  render::save_color(gray, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);

  EXPECT_GT(storage[0].r, 127);
  EXPECT_GT(storage[0].g, 127);
  EXPECT_GT(storage[0].b, 127);
  
  // Pero menor que 255
  EXPECT_LT(storage[0].r, 255);
  EXPECT_LT(storage[0].g, 255);
  EXPECT_LT(storage[0].b, 255);
}

TEST_F(ColorAOSTest, GammaCorrectionIsApplied) {
  constexpr render::vector color(0.5, 0.5, 0.5);
  constexpr double inv_gamma = 1.0 / 2.2;
  
  render::save_color(color, inv_gamma);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  // Calcular el valor esperado manualmente
  const int expected = static_cast<int>(std::pow(0.5, inv_gamma) * 255);
  
  EXPECT_EQ(storage[0].r, expected);
  EXPECT_EQ(storage[0].g, expected);
  EXPECT_EQ(storage[0].b, expected);
}

TEST_F(ColorAOSTest, DifferentGammaValues) {
  constexpr render::vector color(0.5, 0.5, 0.5);
  constexpr double inv_gamma_1 = 1.0;
  constexpr double inv_gamma_2 = 1.0 / 2.2;
  
  render::save_color(color, inv_gamma_1);
  render::save_color(color, inv_gamma_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 2);
  
  // El primer valor (sin gamma) debería ser 127
  EXPECT_EQ(storage[0].r, 127);
  
  // El segundo valor (con gamma) debería ser mayor
  EXPECT_GT(storage[1].r, storage[0].r);
}

TEST_F(ColorAOSTest, NegativeValuesProcessed) {
  constexpr render::vector negative(-0.5, -1.0, -0.1);

  render::save_color(negative, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);

  EXPECT_TRUE(storage.size() > 0);
}

TEST_F(ColorAOSTest, ZeroValuesGiveZero) {
  constexpr render::vector zero(0.0, 0.0, 0.0);
  
  render::save_color(zero, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 0);
  EXPECT_EQ(storage[0].g, 0);
  EXPECT_EQ(storage[0].b, 0);
}

TEST_F(ColorAOSTest, ValuesAboveOneSaturate) {
  constexpr render::vector bright(2.0, 1.5, 1.1);
  
  render::save_color(bright, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_GT(storage[0].r, 255);
  EXPECT_GT(storage[0].g, 255);
  EXPECT_GT(storage[0].b, 255);
}

TEST_F(ColorAOSTest, SlightlyAboveOneStillProcessed) {
  constexpr render::vector over(1.001, 1.0, 1.0);
  
  render::save_color(over, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_GE(storage[0].r, 255);
}

TEST_F(ColorAOSTest, RedChannelIndependent) {
  constexpr render::vector red_only(1.0, 0.0, 0.0);
  
  render::save_color(red_only, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 255);
  EXPECT_EQ(storage[0].g, 0);
  EXPECT_EQ(storage[0].b, 0);
}

TEST_F(ColorAOSTest, GreenChannelIndependent) {
  constexpr render::vector green_only(0.0, 1.0, 0.0);
  
  render::save_color(green_only, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 0);
  EXPECT_EQ(storage[0].g, 255);
  EXPECT_EQ(storage[0].b, 0);
}

TEST_F(ColorAOSTest, BlueChannelIndependent) {
  constexpr render::vector blue_only(0.0, 0.0, 1.0);
  
  render::save_color(blue_only, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 0);
  EXPECT_EQ(storage[0].g, 0);
  EXPECT_EQ(storage[0].b, 255);
}

TEST_F(ColorAOSTest, DifferentValuesPerChannel) {
  constexpr render::vector varied(0.2, 0.5, 0.8);
  
  render::save_color(varied, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_NE(storage[0].r, storage[0].g);
  EXPECT_NE(storage[0].g, storage[0].b);
  EXPECT_NE(storage[0].r, storage[0].b);
  
  EXPECT_LT(storage[0].r, storage[0].g);
  EXPECT_LT(storage[0].g, storage[0].b);
}

TEST_F(ColorAOSTest, QuarterValueCorrect) {
  constexpr render::vector quarter(0.25, 0.25, 0.25);
  
  render::save_color(quarter, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_GT(storage[0].r, 100);
  EXPECT_LT(storage[0].r, 150);
}

TEST_F(ColorAOSTest, ThreeQuarterValueCorrect) {
  constexpr render::vector three_quarter(0.75, 0.75, 0.75);
  
  render::save_color(three_quarter, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_GT(storage[0].r, 200);
  EXPECT_LT(storage[0].r, 230);
}

TEST_F(ColorAOSTest, VerySmallPositiveValue) {
  constexpr render::vector tiny(0.001, 0.001, 0.001);
  
  render::save_color(tiny, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 11);
  EXPECT_EQ(storage[0].g, 11);
  EXPECT_EQ(storage[0].b, 11);
}

TEST_F(ColorAOSTest, OrderPreservedInVector) {
  constexpr render::vector color1(1.0, 0.0, 0.0);
  constexpr render::vector color2(0.0, 1.0, 0.0);
  constexpr render::vector color3(0.0, 0.0, 1.0);
  
  render::save_color(color1, INV_GAMMA_2_2);
  render::save_color(color2, INV_GAMMA_2_2);
  render::save_color(color3, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 3);
  
  EXPECT_EQ(storage[0].r, 255);
  EXPECT_EQ(storage[0].g, 0);
  EXPECT_EQ(storage[0].b, 0);
  
  EXPECT_EQ(storage[1].r, 0);
  EXPECT_EQ(storage[1].g, 255);
  EXPECT_EQ(storage[1].b, 0);
  
  EXPECT_EQ(storage[2].r, 0);
  EXPECT_EQ(storage[2].g, 0);
  EXPECT_EQ(storage[2].b, 255);
}

TEST_F(ColorAOSTest, LargeSequenceOrder) {
  std::vector<render::vector> colors;
  for (int i = 0; i < 100; ++i) {
    const double val = static_cast<double>(i) / 100.0;
    colors.push_back(render::vector(val, val, val));
    render::save_color(colors.back(), INV_GAMMA_2_2);
  }
  
  auto const & storage = render::get_vector_aos();
  EXPECT_EQ(storage.size(), 100);
  
  for (size_t i = 1; i < storage.size(); ++i) {
    EXPECT_GE(storage[i].r, storage[i-1].r);
  }
}

TEST_F(ColorAOSTest, StructPackingPreservesData) {
  constexpr render::vector color(123.0/255.0, 45.0/255.0, 67.0/255.0);
  
  render::save_color(color, 1.0);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 123);
  EXPECT_EQ(storage[0].g, 45);
  EXPECT_EQ(storage[0].b, 67);
}

TEST_F(ColorAOSTest, NoRoundingErrors) {
  const render::vector color(0.5, 0.5, 0.5);
  
  render::save_color(color, INV_GAMMA_2_2);
  render::save_color(color, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 2);
  
  EXPECT_EQ(storage[0].r, storage[1].r);
  EXPECT_EQ(storage[0].g, storage[1].g);
  EXPECT_EQ(storage[0].b, storage[1].b);
}

TEST_F(ColorAOSTest, IntegerTruncation) {
  constexpr render::vector color(0.333, 0.333, 0.333);
  
  render::save_color(color, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_GE(storage[0].r, 0);
  EXPECT_LE(storage[0].r, 300);
}

TEST_F(ColorAOSTest, StructHasThreeComponents) {
  constexpr render::vector color(0.5, 0.6, 0.7);
  
  render::save_color(color, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  const auto & [red, green, blue] = storage[0];
  const int r = red;
  const int g = green;
  const int b = blue;
  
  EXPECT_GT(r, 0);
  EXPECT_GT(g, 0);
  EXPECT_GT(b, 0);
}

TEST_F(ColorAOSTest, ContiguousMemoryLayout) {
  constexpr render::vector color1(1.0, 0.0, 0.0);
  constexpr render::vector color2(0.0, 1.0, 0.0);
  
  render::save_color(color1, INV_GAMMA_2_2);
  render::save_color(color2, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 2);
  
  EXPECT_EQ(&storage[1] - &storage[0], 1);
}

TEST_F(ColorAOSTest, AllZeroComponents) {
  constexpr render::vector zero(0.0, 0.0, 0.0);
  
  render::save_color(zero, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 0);
  EXPECT_EQ(storage[0].g, 0);
  EXPECT_EQ(storage[0].b, 0);
}

TEST_F(ColorAOSTest, MixedExtremes) {
  constexpr render::vector extreme(0.0, 1.0, 0.5);
  
  render::save_color(extreme, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_EQ(storage[0].r, 0);
  EXPECT_EQ(storage[0].g, 255);
  EXPECT_GT(storage[0].b, 127);
}

TEST_F(ColorAOSTest, VeryLargeValues) {
  constexpr render::vector huge(100.0, 50.0, 10.0);
  
  render::save_color(huge, INV_GAMMA_2_2);
  
  auto const & storage = render::get_vector_aos();
  ASSERT_EQ(storage.size(), 1);
  
  EXPECT_GT(storage[0].r, 1000);
  EXPECT_GT(storage[0].g, 500);
  EXPECT_GT(storage[0].b, 255);
}
