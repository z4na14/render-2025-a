#include <algorithm>
#include <cmath>
#include <gsl/gsl>
#include <gtest/gtest.h>
#include <tuple>
#include <vector>

#include "color_soa.hpp"
#include "vector.hpp"

namespace {

  void save_color(render::vector const & rgb, double const inv_gamma) {
    // Se les aplica la correción de gamma y se normaliza a 8 bits
    double const r_clamped = std::max(0.0, rgb.x);
    double const g_clamped = std::max(0.0, rgb.y);
    double const b_clamped = std::max(0.0, rgb.z);

    int const r_corr = gsl::narrow_cast<int>(std::pow(r_clamped, inv_gamma) * 255);
    int const g_corr = gsl::narrow_cast<int>(std::pow(g_clamped, inv_gamma) * 255);
    int const b_corr = gsl::narrow_cast<int>(std::pow(b_clamped, inv_gamma) * 255);

    render::get_structure_soa().r.push_back(r_corr);
    render::get_structure_soa().g.push_back(g_corr);
    render::get_structure_soa().b.push_back(b_corr);
  }

  class ColorSoaTest : public ::testing::Test {
  protected:
    void TearDown() override {
      render::get_structure_soa().r.clear();
      render::get_structure_soa().g.clear();
      render::get_structure_soa().b.clear();
    }

    void static check_last_color(int const expected_r, int const expected_g, int const expected_b) {
      auto & [r, g, b] = render::get_structure_soa();
      ASSERT_FALSE(r.empty());
      ASSERT_FALSE(g.empty());
      ASSERT_FALSE(b.empty());

      EXPECT_EQ(r.back(), expected_r);
      EXPECT_EQ(g.back(), expected_g);
      EXPECT_EQ(b.back(), expected_b);
    }
  };

  using TestParams = std::tuple<render::vector, double, std::vector<int>>;

  class ColorSoaParamTest : public ColorSoaTest,
                            public ::testing::WithParamInterface<TestParams> { };

  TEST_P(ColorSoaParamTest, HandlesVariousColorsAndGammas) {
    auto [input_vector, inv_gamma, expected_output] = GetParam();

    save_color(input_vector, inv_gamma);

    int const expected_r = expected_output[0];
    int const expected_g = expected_output[1];
    int const expected_b = expected_output[2];

    check_last_color(expected_r, expected_g, expected_b);
  }

  render::vector v(double x, double y, double z) {
    return {x, y, z};
  }

  std::vector<int> i(int r, int g, int b) {
    return {r, g, b};
  }

  double constexpr G = 1.0 / 2.2;

  INSTANTIATE_TEST_SUITE_P(ColorConversionTests, ColorSoaParamTest,
                           ::testing::Values(TestParams{v(0.2, 0.2, 0.2), G, i(122, 122, 122)},

                                             TestParams{v(0.8, 0.8, 0.8), G, i(230, 230, 230)},

                                             TestParams{v(0.8, 0.5, 0.1), G, i(230, 186, 89)},

                                             TestParams{v(0.1, 0.5, 0.8), G, i(89, 186, 230)},

                                             TestParams{v(0.25, 0.75, 0), G, i(135, 223, 0)},

                                             TestParams{v(-0.1, 0.5, 0.5), G, i(0, 186, 186)}));

  TEST_F(ColorSoaTest, HandlesMultipleSequentialCalls) {
    auto & [r, g, b] = render::get_structure_soa();

    ASSERT_TRUE(r.empty());

    save_color(v(1, 0, 0), 1.0);
    EXPECT_EQ(r.size(), 1);
    check_last_color(255, 0, 0);

    save_color(v(0, 1, 0), 1.0);
    EXPECT_EQ(r.size(), 2);
    check_last_color(0, 255, 0);  // Comprueba el último

    save_color(v(0, 0, 1), 1.0);
    EXPECT_EQ(r.size(), 3);
    check_last_color(0, 0, 255);  // Comprueba el último
  }

}  // namespace
