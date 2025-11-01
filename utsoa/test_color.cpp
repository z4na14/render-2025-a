#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <vector>
#include <cmath>
#include <tuple>

#include "color_soa.hpp"
#include "vector.hpp"

using namespace render;

class ColorSoaTest : public ::testing::Test {
protected:
    void TearDown() override {
        get_structure_soa().r.clear();
        get_structure_soa().g.clear();
        get_structure_soa().b.clear();
    }

    void static check_last_color(const int expected_r, const int expected_g, const int expected_b) {
        auto& [r, g, b] = get_structure_soa();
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
                          public ::testing::WithParamInterface<TestParams> {
};

TEST_P(ColorSoaParamTest, HandlesVariousColorsAndGammas) {
    auto [input_vector, inv_gamma, expected_output] = GetParam();
    
    save_color(input_vector, inv_gamma);

    const int expected_r = expected_output[0];
    const int expected_g = expected_output[1];
    const int expected_b = expected_output[2];
    
    check_last_color(expected_r, expected_g, expected_b);
}

render::vector v(double x, double y, double z) { return {x, y, z}; }
std::vector<int> i(int r, int g, int b) { return {r, g, b}; }

double constexpr G = 1.0 / 2.2;
double constexpr G1 = 1.0;

INSTANTIATE_TEST_SUITE_P(
    ColorConversionTests,
    ColorSoaParamTest,
    ::testing::Values(
        TestParams{ v(0.2, 0.2, 0.2), G,  i(122, 122, 122)},

        TestParams{ v(0.8, 0.8, 0.8), G,  i(230, 230, 230)},

        TestParams{ v(0.8, 0.5, 0.1), G,  i(230, 186, 89) },

        TestParams{ v(0.1, 0.5, 0.8), G,  i(89, 186, 230) },

        TestParams{ v(0.25, 0.75, 0), G,  i(135, 223, 0)  },

        TestParams{ v(-0.1, 0.5, 0.5), G, i(0, 186, 186) }
    )
);


TEST_F(ColorSoaTest, HandlesMultipleSequentialCalls) {
    auto& [r, g, b] = get_structure_soa();
    
    ASSERT_TRUE(r.empty());

    save_color(v(1, 0, 0), 1.0);
    EXPECT_EQ(r.size(), 1);
    check_last_color(255, 0, 0);

    save_color(v(0, 1, 0), 1.0);
    EXPECT_EQ(r.size(), 2);
    check_last_color(0, 255, 0); // Comprueba el último

    save_color(v(0, 0, 1), 1.0);
    EXPECT_EQ(r.size(), 3);
    check_last_color(0, 0, 255); // Comprueba el último
    
    EXPECT_THAT(r, ::testing::ElementsAre(255, 0, 0));
    EXPECT_THAT(g, ::testing::ElementsAre(0, 255, 0));
    EXPECT_THAT(b, ::testing::ElementsAre(0, 0, 255));
}