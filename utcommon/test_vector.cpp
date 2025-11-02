#include <gtest/gtest.h>
#include <cmath>
#include <numbers>

#include "vector.hpp"

namespace {
  constexpr double EPSILON = 1e-9;

  bool almost_equal(double const a, double const b) {
    return std::abs(a - b) < EPSILON;
  }

  bool vector_almost_equal(render::vector const& v1, render::vector const& v2) {
    return almost_equal(v1.x, v2.x) and
           almost_equal(v1.y, v2.y) and
           almost_equal(v1.z, v2.z);
  }
}

// Tests para magnitude()
TEST(VectorTest, MagnitudeZeroVector) {
  constexpr render::vector v(0.0, 0.0, 0.0);
  EXPECT_DOUBLE_EQ(v.magnitude(), 0.0);
}

TEST(VectorTest, MagnitudeUnitVectors) {
  EXPECT_DOUBLE_EQ(render::vector(1.0, 0.0, 0.0).magnitude(), 1.0);
  EXPECT_DOUBLE_EQ(render::vector(0.0, 1.0, 0.0).magnitude(), 1.0);
  EXPECT_DOUBLE_EQ(render::vector(0.0, 0.0, 1.0).magnitude(), 1.0);
}

TEST(VectorTest, MagnitudePositiveValues) {
  constexpr render::vector v(3.0, 4.0, 0.0);
  EXPECT_DOUBLE_EQ(v.magnitude(), 5.0);

  constexpr render::vector v2(1.0, 2.0, 2.0);
  EXPECT_DOUBLE_EQ(v2.magnitude(), 3.0);
}

TEST(VectorTest, MagnitudeNegativeValues) {
  constexpr render::vector v(-3.0, -4.0, 0.0);
  EXPECT_DOUBLE_EQ(v.magnitude(), 5.0);
}

TEST(VectorTest, MagnitudeMixedValues) {
  constexpr render::vector v(2.0, -3.0, 6.0);
  EXPECT_DOUBLE_EQ(v.magnitude(), 7.0);
}

// Tests para normalize()
TEST(VectorTest, NormalizeUnitVector) {
  constexpr render::vector v(1.0, 0.0, 0.0);
  const render::vector normalized = v.normalize();
  EXPECT_TRUE(vector_almost_equal(normalized, render::vector(1.0, 0.0, 0.0)));
  EXPECT_TRUE(almost_equal(normalized.magnitude(), 1.0));
}

TEST(VectorTest, NormalizeRegularVector) {
  constexpr render::vector v(3.0, 4.0, 0.0);
  const render::vector normalized = v.normalize();
  EXPECT_TRUE(vector_almost_equal(normalized, render::vector(0.6, 0.8, 0.0)));
  EXPECT_TRUE(almost_equal(normalized.magnitude(), 1.0));
}

TEST(VectorTest, NormalizeNegativeVector) {
  constexpr render::vector v(-1.0, -1.0, -1.0);
  const render::vector normalized = v.normalize();
  EXPECT_TRUE(almost_equal(normalized.magnitude(), 1.0));
  constexpr double expected = -1.0 / std::numbers::sqrt3;
  EXPECT_TRUE(almost_equal(normalized.x, expected));
  EXPECT_TRUE(almost_equal(normalized.y, expected));
  EXPECT_TRUE(almost_equal(normalized.z, expected));
}

// ===== Tests para invert() =====
TEST(VectorTest, InvertZeroVector) {
  constexpr render::vector v(0.0, 0.0, 0.0);
  constexpr render::vector inverted = v.invert();
  EXPECT_TRUE(vector_almost_equal(inverted, render::vector(0.0, 0.0, 0.0)));
}

TEST(VectorTest, InvertPositiveVector) {
  constexpr render::vector v(1.0, 2.0, 3.0);
  constexpr render::vector inverted = v.invert();
  EXPECT_TRUE(vector_almost_equal(inverted, render::vector(-1.0, -2.0, -3.0)));
}

TEST(VectorTest, InvertNegativeVector) {
  constexpr render::vector v(-5.0, -10.0, -15.0);
  constexpr render::vector inverted = v.invert();
  EXPECT_TRUE(vector_almost_equal(inverted, render::vector(5.0, 10.0, 15.0)));
}

TEST(VectorTest, InvertMixedVector) {
  constexpr render::vector v(1.0, -2.0, 3.0);
  constexpr render::vector inverted = v.invert();
  EXPECT_TRUE(vector_almost_equal(inverted, render::vector(-1.0, 2.0, -3.0)));
}

// Tests para operator+
TEST(VectorTest, AdditionZeroVectors) {
  constexpr render::vector v1(0.0, 0.0, 0.0);
  constexpr render::vector v2(0.0, 0.0, 0.0);
  constexpr render::vector result = v1 + v2;
  EXPECT_TRUE(vector_almost_equal(result, render::vector(0.0, 0.0, 0.0)));
}

TEST(VectorTest, AdditionPositiveVectors) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(4.0, 5.0, 6.0);
  constexpr render::vector result = v1 + v2;
  EXPECT_TRUE(vector_almost_equal(result, render::vector(5.0, 7.0, 9.0)));
}

TEST(VectorTest, AdditionMixedVectors) {
  constexpr render::vector v1(1.0, -2.0, 3.0);
  constexpr render::vector v2(-4.0, 5.0, -6.0);
  constexpr render::vector result = v1 + v2;
  EXPECT_TRUE(vector_almost_equal(result, render::vector(-3.0, 3.0, -3.0)));
}

// Tests para operator-
TEST(VectorTest, SubtractionZeroVectors) {
  constexpr render::vector v1(0.0, 0.0, 0.0);
  constexpr render::vector v2(0.0, 0.0, 0.0);
  constexpr render::vector result = v1 - v2;
  EXPECT_TRUE(vector_almost_equal(result, render::vector(0.0, 0.0, 0.0)));
}

TEST(VectorTest, SubtractionSameVector) {
  constexpr render::vector v1(5.0, 10.0, 15.0);
  constexpr render::vector v2(5.0, 10.0, 15.0);
  constexpr render::vector result = v1 - v2;
  EXPECT_TRUE(vector_almost_equal(result, render::vector(0.0, 0.0, 0.0)));
}

TEST(VectorTest, SubtractionPositiveVectors) {
  constexpr render::vector v1(10.0, 20.0, 30.0);
  constexpr render::vector v2(1.0, 2.0, 3.0);
  constexpr render::vector result = v1 - v2;
  EXPECT_TRUE(vector_almost_equal(result, render::vector(9.0, 18.0, 27.0)));
}

// ===== Tests para scalar_multiply() =====
TEST(VectorTest, ScalarMultiplyZero) {
  constexpr render::vector v(1.0, 2.0, 3.0);
  constexpr render::vector result = v.scalar_multiply(0.0);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(0.0, 0.0, 0.0)));
}

TEST(VectorTest, ScalarMultiplyOne) {
  constexpr render::vector v(1.0, 2.0, 3.0);
  constexpr render::vector result = v.scalar_multiply(1.0);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(1.0, 2.0, 3.0)));
}

TEST(VectorTest, ScalarMultiplyPositive) {
  constexpr render::vector v(1.0, 2.0, 3.0);
  constexpr render::vector result = v.scalar_multiply(2.5);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(2.5, 5.0, 7.5)));
}

TEST(VectorTest, ScalarMultiplyNegative) {
  constexpr render::vector v(1.0, 2.0, 3.0);
  constexpr render::vector result = v.scalar_multiply(-3.0);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(-3.0, -6.0, -9.0)));
}

// ===== Tests para scalar_division() =====
TEST(VectorTest, ScalarDivisionOne) {
  constexpr render::vector v(2.0, 4.0, 6.0);
  const render::vector result = v.scalar_division(1.0);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(2.0, 4.0, 6.0)));
}

TEST(VectorTest, ScalarDivisionPositive) {
  constexpr render::vector v(10.0, 20.0, 30.0);
  const render::vector result = v.scalar_division(2.0);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(5.0, 10.0, 15.0)));
}

TEST(VectorTest, ScalarDivisionNegative) {
  constexpr render::vector v(6.0, 9.0, 12.0);
  const render::vector result = v.scalar_division(-3.0);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(-2.0, -3.0, -4.0)));
}

TEST(VectorTest, ScalarDivisionFractional) {
  constexpr render::vector v(1.0, 1.0, 1.0);
  const render::vector result = v.scalar_division(0.5);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(2.0, 2.0, 2.0)));
}

// Tests para scalar_product()
TEST(VectorTest, ScalarProductOrthogonal) {
  constexpr render::vector v1(1.0, 0.0, 0.0);
  constexpr render::vector v2(0.0, 1.0, 0.0);
  EXPECT_DOUBLE_EQ(v1.scalar_product(v2), 0.0);
}

TEST(VectorTest, ScalarProductParallel) {
  constexpr render::vector v1(1.0, 0.0, 0.0);
  constexpr render::vector v2(2.0, 0.0, 0.0);
  EXPECT_DOUBLE_EQ(v1.scalar_product(v2), 2.0);
}

TEST(VectorTest, ScalarProductGeneral) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(4.0, 5.0, 6.0);
  EXPECT_DOUBLE_EQ(v1.scalar_product(v2), 32.0); // 1*4 + 2*5 + 3*6
}

TEST(VectorTest, ScalarProductNegative) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(-1.0, -2.0, -3.0);
  EXPECT_DOUBLE_EQ(v1.scalar_product(v2), -14.0);
}

TEST(VectorTest, ScalarProductZeroVector) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(0.0, 0.0, 0.0);
  EXPECT_DOUBLE_EQ(v1.scalar_product(v2), 0.0);
}

// ===== Tests para cross_product() =====
TEST(VectorTest, CrossProductOrthogonalBasis) {
  constexpr render::vector i(1.0, 0.0, 0.0);
  constexpr render::vector j(0.0, 1.0, 0.0);
  constexpr render::vector k = i.cross_product(j);
  EXPECT_TRUE(vector_almost_equal(k, render::vector(0.0, 0.0, 1.0)));
}

TEST(VectorTest, CrossProductAnticommutative) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(4.0, 5.0, 6.0);
  constexpr render::vector c1 = v1.cross_product(v2);
  constexpr render::vector c2 = v2.cross_product(v1);
  EXPECT_TRUE(vector_almost_equal(c1, c2.invert()));
}

TEST(VectorTest, CrossProductParallelVectors) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(2.0, 4.0, 6.0);
  constexpr render::vector result = v1.cross_product(v2);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(0.0, 0.0, 0.0)));
}

TEST(VectorTest, CrossProductGeneral) {
  constexpr render::vector v1(1.0, 0.0, 0.0);
  constexpr render::vector v2(0.0, 1.0, 0.0);
  constexpr render::vector result = v1.cross_product(v2);
  EXPECT_TRUE(vector_almost_equal(result, render::vector(0.0, 0.0, 1.0)));
}

TEST(VectorTest, CrossProductOrthogonality) {
  constexpr render::vector v1(1.0, 2.0, 3.0);
  constexpr render::vector v2(4.0, 5.0, 6.0);
  constexpr render::vector cross = v1.cross_product(v2);
  // El producto vectorial debe ser perpendicular a ambos vectores
  EXPECT_TRUE(almost_equal(cross.scalar_product(v1), 0.0));
  EXPECT_TRUE(almost_equal(cross.scalar_product(v2), 0.0));
}

// ===== Tests para get_radians() =====
TEST(UtilTest, GetRadiansZero) {
  EXPECT_DOUBLE_EQ(util::get_radians(0.0), 0.0);
}

TEST(UtilTest, GetRadians90) {
  constexpr double result = util::get_radians(90.0);
  EXPECT_TRUE(almost_equal(result, std::numbers::pi / 2.0));
}

TEST(UtilTest, GetRadians180) {
  constexpr double result = util::get_radians(180.0);
  EXPECT_TRUE(almost_equal(result, std::numbers::pi));
}

TEST(UtilTest, GetRadians360) {
  constexpr double result = util::get_radians(360.0);
  EXPECT_TRUE(almost_equal(result, 2.0 * std::numbers::pi));
}

TEST(UtilTest, GetRadiansNegative) {
  constexpr double result = util::get_radians(-90.0);
  EXPECT_TRUE(almost_equal(result, -std::numbers::pi / 2.0));
}