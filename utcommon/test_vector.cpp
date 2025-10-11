#include <gtest/gtest.h>

#include "vector.hpp"

TEST(test_vector, magnitude_zero) {
    parse::vector vec{0.0, 0.0, 0.0};
    EXPECT_EQ(vec.magnitude(), 0.0);
}

TEST(test_vector, magnitude_positive) {
    parse::vector vec{3.0, 4.0, 0.0};
    EXPECT_EQ(vec.magnitude(), 5.0);
}