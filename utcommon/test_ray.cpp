#include <cmath>
#include <gtest/gtest.h>
#include <array>
#include <string>
#include <numbers>

#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace {

  constexpr double EPSILON = 1e-6;

  bool vectors_equal(render::vector const & a, render::vector const & b,
                     double const eps = EPSILON) {
    return std::abs(a.x - b.x) < eps and std::abs(a.y - b.y) < eps and std::abs(a.z - b.z) < eps;
  }

  // Crea un background por defecto para el rayo
  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> create_default_background() {
    std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> bg{};
    for (auto & v : bg) {
      v = render::vector(0, 0, 0);
    }
    return bg;
  }

  render::ray create_test_ray(render::vector const & origin, render::vector const & direction,
                              double const initial_distance = render::DISTANCIA) {
    // bg no se modifica después de la inicialización
    auto const bg = create_default_background();
    render::ray ray(origin, direction.normalize(), 0, bg);
    ray.distance     = initial_distance;
    ray.intersection = false;
    return ray;
  }

  parse::material create_test_material(std::string const & type = "matte") {
    parse::material mat(type);
    mat.parameters = {0.5, 0.5, 0.5};  // Parámetros de ejemplo
    return mat;
  }

}  // namespace

TEST(AssignRayTest, ValidAssignment) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 1, 0);
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, distance, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal));
  EXPECT_EQ(ray.material.type, "matte");
}

TEST(AssignRayTest, UpdatesAllFields) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 0, 1);
  constexpr double distance      = 10.0;
  parse::material const material = create_test_material("diffuse");

  render::assign_ray(ray, distance, normal, material);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 10.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal));
  EXPECT_TRUE(vectors_equal(ray.normal, normal.invert()));  // Front face false
  EXPECT_EQ(ray.material.type, "diffuse");
}

TEST(AssignRayTest, RejectsDistanceBelowMinimum) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  double const original_distance = ray.distance;
  constexpr render::vector normal(0, 1, 0);
  constexpr double too_close     = MIN_DISTANCE / 2.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, too_close, normal, material);

  // No debería actualizar nada
  EXPECT_FALSE(ray.intersection);
  EXPECT_NEAR(ray.distance, original_distance, EPSILON);
}

TEST(AssignRayTest, AcceptsDistanceAtMinimum) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 1, 0);
  constexpr double at_minimum    = MIN_DISTANCE * 1.01;  // Ligeramente por encima
  parse::material const material = create_test_material();

  render::assign_ray(ray, at_minimum, normal, material);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, at_minimum, EPSILON);
}

TEST(AssignRayTest, RejectsNegativeDistance) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  double const original_distance = ray.distance;
  constexpr render::vector normal(0, 1, 0);
  constexpr double negative      = -1.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, negative, normal, material);

  EXPECT_FALSE(ray.intersection);
  EXPECT_NEAR(ray.distance, original_distance, EPSILON);
}

TEST(AssignRayTest, RejectsDistanceEqualToCurrent) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction, 10.0);

  constexpr render::vector normal(0, 1, 0);
  constexpr double same_distance = 10.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, same_distance, normal, material);

  // No debería actualizar porque distance >= ray.distance
  EXPECT_FALSE(ray.intersection);
}

TEST(AssignRayTest, RejectsDistanceGreaterThanCurrent) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction, 10.0);

  constexpr render::vector normal(0, 1, 0);
  constexpr double farther       = 15.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, farther, normal, material);

  EXPECT_FALSE(ray.intersection);
  EXPECT_NEAR(ray.distance, 10.0, EPSILON);
}

TEST(AssignRayTest, AcceptsCloserDistance) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction, 10.0);

  constexpr render::vector normal(0, 1, 0);
  constexpr double closer        = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, closer, normal, material);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, closer, EPSILON);
}

TEST(AssignRayTest, FrontFaceWhenRayOppositeToNormal) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);  // Rayo hacia +X
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(-1, 0, 0);  // Normal apuntando hacia -X (opuesta al rayo)
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  // front_face debería ser true porque direction · normal < 0
  EXPECT_TRUE(ray.outwards);
  // La normal de sombreado debería ser igual a la geométrica
  EXPECT_TRUE(vectors_equal(ray.normal, normal));
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal));
}

TEST(AssignRayTest, BackFaceWhenRaySameDirectionAsNormal) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);  // Rayo hacia +X
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(1, 0, 0);  // Normal apuntando hacia +X (misma dirección)
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  // front_face debería ser false porque direction · normal > 0
  EXPECT_FALSE(ray.outwards);
  // La normal de sombreado debería estar invertida
  EXPECT_TRUE(vectors_equal(ray.normal, normal.invert()));
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal));
}

TEST(AssignRayTest, NormalPerpendicularToRay) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);  // Rayo hacia +X
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 1, 0);  // Normal perpendicular (producto escalar = 0)
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  // Producto escalar = 0, no es < 0, por lo tanto front_face = false
  EXPECT_FALSE(ray.outwards);
  EXPECT_TRUE(vectors_equal(ray.normal, normal.invert()));
}

TEST(AssignRayTest, DiagonalNormalFrontFace) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 1, 0);
  render::ray ray = create_test_ray(origin, direction);

  // normal no puede ser const porque se modifica
  render::vector normal(-1, -1, 0);  // Opuesta a la dirección
  normal                         = normal.normalize();
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  EXPECT_TRUE(ray.outwards);
  EXPECT_TRUE(vectors_equal(ray.normal, normal));
}

TEST(AssignRayTest, DiagonalNormalBackFace) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 1, 0);
  render::ray ray = create_test_ray(origin, direction);

  // normal no puede ser const porque se modifica
  render::vector normal(1, 1, 0);  // Misma dirección
  normal                         = normal.normalize();
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  EXPECT_FALSE(ray.outwards);
  EXPECT_TRUE(vectors_equal(ray.normal, normal.invert()));
}

TEST(AssignRayTest, OriginNotUpdated) {
  constexpr render::vector origin(1, 2, 3);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  render::vector const original_origin = ray.origin;
  constexpr render::vector normal(0, 1, 0);
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  // El origen NO debería cambiar
  EXPECT_TRUE(vectors_equal(ray.origin, original_origin));
}

TEST(AssignRayTest, MaterialTypeCopied) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 1, 0);
  constexpr double distance = 5.0;
  // material no puede ser const porque se modifica
  parse::material material("reflective");
  material.parameters = {0.8, 0.2, 0.1};

  render::assign_ray(ray, distance, normal, material);

  EXPECT_EQ(ray.material.type, "reflective");
  EXPECT_EQ(ray.material.parameters.size(), 3);
  EXPECT_NEAR(ray.material.parameters[0], 0.8, EPSILON);
}

TEST(AssignRayTest, UpdatesToCloserIntersection) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction, render::DISTANCIA);

  // Primera intersección a distancia 10
  constexpr render::vector normal1(0, 1, 0);
  parse::material const material1 = create_test_material("mat1");
  render::assign_ray(ray, 10.0, normal1, material1);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 10.0, EPSILON);
  EXPECT_EQ(ray.material.type, "mat1");

  // Segunda intersección más cercana a distancia 5
  constexpr render::vector normal2(0, 0, 1);
  parse::material const material2 = create_test_material("mat2");
  render::assign_ray(ray, 5.0, normal2, material2);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 5.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal2));
  EXPECT_EQ(ray.material.type, "mat2");

  // Tercera intersección más lejana a distancia 8 (debería rechazarse)
  constexpr render::vector normal3(1, 0, 0);
  parse::material const material3 = create_test_material("mat3");
  render::assign_ray(ray, 8.0, normal3, material3);

  // No debería actualizarse
  EXPECT_NEAR(ray.distance, 5.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal2));
  EXPECT_EQ(ray.material.type, "mat2");
}

TEST(RayAtTest, CalculatesPointAlongRay) {
  constexpr render::vector origin(1, 2, 3);
  constexpr render::vector direction(1, 0, 0);
  // ray no se modifica, solo se lee, por lo que puede ser const
  render::ray const ray = create_test_ray(origin, direction);

  render::vector const point = ray.at(5.0);

  EXPECT_TRUE(vectors_equal(point, render::vector(6, 2, 3)));
}

TEST(RayAtTest, AtZeroReturnsOrigin) {
  constexpr render::vector origin(1, 2, 3);
  constexpr render::vector direction(1, 0, 0);
  render::ray const ray = create_test_ray(origin, direction);

  render::vector const point = ray.at(0.0);

  EXPECT_TRUE(vectors_equal(point, origin));
}

TEST(RayAtTest, NegativeLambda) {
  constexpr render::vector origin(5, 5, 5);
  constexpr render::vector direction(1, 0, 0);
  render::ray const ray = create_test_ray(origin, direction);

  render::vector const point = ray.at(-2.0);

  EXPECT_TRUE(vectors_equal(point, render::vector(3, 5, 5)));
}

TEST(RayAtTest, DiagonalDirection) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 1, 1);
  render::ray const ray = create_test_ray(origin, direction);

  // La dirección está normalizada en create_test_ray
  double constexpr sqrt3         = std::numbers::sqrt3;
  render::vector const point = ray.at(sqrt3);

  EXPECT_NEAR(point.x, 1.0, EPSILON);
  EXPECT_NEAR(point.y, 1.0, EPSILON);
  EXPECT_NEAR(point.z, 1.0, EPSILON);
}

TEST(AssignRayTest, VerySmallValidDistance) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 1, 0);
  constexpr double small_valid   = MIN_DISTANCE * 1.1;
  parse::material const material = create_test_material();

  render::assign_ray(ray, small_valid, normal, material);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, small_valid, EPSILON);
}

TEST(AssignRayTest, VeryLargeDistance) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  constexpr render::vector normal(0, 1, 0);
  constexpr double very_large    = 1e6;
  parse::material const material = create_test_material();

  render::assign_ray(ray, very_large, normal, material);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, very_large, EPSILON);
}

TEST(AssignRayTest, NormalizedNormalNotRequired) {
  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_test_ray(origin, direction);

  // Normal no normalizada
  constexpr render::vector normal(0, 5, 0);
  constexpr double distance      = 5.0;
  parse::material const material = create_test_material();

  render::assign_ray(ray, distance, normal, material);

  EXPECT_TRUE(ray.intersection);
  // La función no normaliza, solo almacena
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, normal));
}

TEST(VectorEqualTest, HandlesDifferentEpsilon) {
  constexpr render::vector a(1.0, 1.0, 1.0);
  constexpr render::vector b(1.001, 1.001, 1.001);

  EXPECT_FALSE(vectors_equal(a, b));

  EXPECT_TRUE(vectors_equal(a, b, 0.01));
}
