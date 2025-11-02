#include <array>
#include <gtest/gtest.h>
#include <utility>

#include "ray.hpp"
#include "shape.hpp"
#include "sphere.hpp"
#include "vector.hpp"
#include <cmath>
#include <stdexcept>
#include <vector>

namespace {

  constexpr double EPSILON = 1e-6;

  // Helper para crear un rayo con valores inicializados
  render::ray create_test_ray(render::vector const & origin, render::vector const & direction) {
    constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> bg{};
    render::ray ray(origin, direction, 0, bg);
    ray.distance     = render::DISTANCIA;
    ray.intersection = false;
    return ray;
  }

}  // namespace

// Tests para las intersecciones de las esferas
TEST(SphereIntersect, NormalHit) {
  // Primer test: Una intersección simple en la esfera
  objects::sphere sphere1{0, 0, 10, 1.0};
  sphere1.material.type = "matte";

  std::vector const spheres{sphere1};
  constexpr render::vector ray_origin{0, 0, 0};
  constexpr render::vector direction{0, 0, 1};

  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> background_color;

  render::ray ray{ray_origin, direction, 0, background_color};
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, ray_origin);

  EXPECT_EQ(ray.distance, 9.0);
  EXPECT_EQ(ray.geometric_normal.z, -1.0);
  EXPECT_EQ(ray.material.type, "matte");
}

TEST(SphereIntersectTest, NonNormalizedDirection) {
  objects::sphere s(0, 0, 10, 1.0);
  s.material.type           = "non_norm_mat";
  std::vector const spheres = {s};

  constexpr render::vector origin(0, 0, 0);

  // Uso de un vector no normalizado
  constexpr render::vector direction(0, 0, 2);

  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> background_array;
  render::ray ray(origin, direction, 0, background_array);
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_NEAR(ray.distance, 4.5, 1e-6);

  EXPECT_NEAR(ray.normal.z, -1.0, 1e-6);
  EXPECT_EQ(ray.material.type, "non_norm_mat");

  render::vector const intersection_point = ray.at(ray.distance);
  EXPECT_NEAR(intersection_point.x, 0.0, 1e-6);
  EXPECT_NEAR(intersection_point.y, 0.0, 1e-6);
  EXPECT_NEAR(intersection_point.z, 9.0, 1e-6);
}

TEST(SphereIntersect, MultipleSpheresClosest) {
  // Segundo test: Interseccion con la esfera más cercana
  objects::sphere sphere1{0, 0, 20, 1.0};
  sphere1.material.type = "matte";

  objects::sphere sphere2{0, 0, 10, 1.0};
  sphere2.material.type = "metal";

  std::vector<objects::sphere> const spheres{sphere1, sphere2};

  constexpr render::vector origin{0, 0, 0};
  constexpr render::vector direction{0, 0, 1};
  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> background;

  render::ray ray{origin, direction, 0, background};
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_DOUBLE_EQ(ray.distance, 9.0);
  EXPECT_EQ(ray.material.type, "metal");
}

TEST(SphereIntersectTest, TangentHit) {
  // Test de rayo tangente con la esfera
  objects::sphere s(0, 0, 10, 1.0);
  s.material.type           = "tangent_mat";
  std::vector const spheres = {s};

  constexpr render::vector origin(1, 0, 0);
  constexpr render::vector direction(0, 0, 1);
  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> background_array;

  render::ray ray(origin, direction, 0, background_array);
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_NEAR(ray.distance, 10.0, 1e-6);

  EXPECT_EQ(ray.geometric_normal.x, 1.0);
  EXPECT_NEAR(ray.geometric_normal.y, 0.0, 1e-6);
  EXPECT_NEAR(ray.geometric_normal.z, 0.0, 1e-6);
  EXPECT_EQ(ray.material.type, "tangent_mat");
}

TEST(SphereIntersectTest, ShadowAcneAvoidance) {
  // Esfera en (0, 0, 0) con radio 1.0
  objects::sphere const s(0, 0, 0, 1.0);
  std::vector<objects::sphere> const spheres = {s};

  constexpr render::vector origin(0, 1.0, 0);

  // La dirección del nuevo rayo es la normal (apuntando hacia afuera)
  render::vector const direction = origin.normalize();  // (0, 1, 0)
  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> background_array;

  render::ray ray(origin, direction, 0, background_array);
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_EQ(ray.distance, render::DISTANCIA);  // No debe haber intersección
}

TEST(SphereTest, GetRadius) {
  objects::sphere const sphere{10, 20, 30, 5.5};
  EXPECT_EQ(sphere.get_radius(), 5.5);
}

TEST(SphereTest, InvalidRadius) {
  EXPECT_THROW({ objects::sphere const s(0, 0, 0, 0.0); }, std::invalid_argument);
  EXPECT_THROW({ objects::sphere const s(1, 1, 1, -10); }, std::invalid_argument);
}

TEST(SphereIntersect, RayMissesSphere) {
  objects::sphere const sphere{0, 0, 10, 1.0};
  std::vector const spheres{sphere};

  // Rayo que pasa por encima de la esfera
  render::vector const origin{0, 5, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_FALSE(ray.intersection);
  EXPECT_EQ(ray.distance, render::DISTANCIA);
}

TEST(SphereIntersect, RayPointsAway) {
  objects::sphere const sphere{0, 0, 10, 1.0};
  std::vector const spheres{sphere};

  // Rayo apuntando en dirección opuesta
  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, -1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(SphereIntersect, EmptySphereList) {
  std::vector<objects::sphere> const spheres;

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_FALSE(ray.intersection);
  EXPECT_EQ(ray.distance, render::DISTANCIA);
}

TEST(SphereIntersect, NegativeDiscriminant) {
  objects::sphere const sphere{10, 10, 10, 1.0};
  std::vector const spheres{sphere};

  // Rayo muy lejos que no intersecta
  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(SphereIntersect, SphereAtOrigin) {
  objects::sphere sphere{0, 0, 0, 2.0};
  sphere.material.type = "test";
  std::vector const spheres{sphere};

  render::vector const origin{-5, 0, 0};
  render::vector const direction{1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 3.0, EPSILON);
  EXPECT_EQ(ray.material.type, "test");
}

TEST(SphereIntersect, SphereWithNegativeCoordinates) {
  objects::sphere const sphere{-5, -5, -5, 1.0};
  std::vector const spheres{sphere};

  render::vector const origin{-5, -5, -10};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 4.0, EPSILON);
}

TEST(SphereIntersect, SphereOffAxis) {
  objects::sphere const sphere{3, 4, 10, 1.0};
  std::vector const spheres{sphere};

  // Rayo que va directamente al centro
  render::vector const origin{3, 4, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 9.0, EPSILON);
}

TEST(SphereIntersect, SmallSphere) {
  objects::sphere const sphere{0, 0, 10, 0.1};
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 9.9, EPSILON);
}

TEST(SphereIntersect, LargeSphere) {
  objects::sphere const sphere{0, 0, 10, 5.0};
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 5.0, EPSILON);
}

TEST(SphereIntersect, RayFromInsideSphere) {
  objects::sphere const sphere{0, 0, 0, 5.0};
  std::vector const spheres{sphere};

  // Origen dentro de la esfera
  render::vector const origin{0, 0, 0};
  render::vector const direction{1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 5.0, EPSILON);
}

TEST(SphereIntersect, RayStartsNearSurface) {
  objects::sphere const sphere{0, 0, 0, 5.0};
  std::vector const spheres{sphere};

  // Origen justo dentro de la superficie
  render::vector const origin{4.9, 0, 0};
  render::vector const direction{1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 0.1, EPSILON);
}

TEST(SphereIntersect, ShadowAcneAvoidance) {
  objects::sphere const sphere{0, 0, 0, 1.0};
  std::vector<objects::sphere> const spheres = {sphere};

  // Rayo desde la superficie apuntando hacia afuera
  render::vector const origin{0, 1.0, 0};
  render::vector const direction = origin.normalize();
  render::ray ray                = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  // No debería auto-intersectar
  EXPECT_FALSE(ray.intersection);
}

TEST(SphereIntersect, VeryCloseIntersectionIgnored) {
  objects::sphere const sphere{0, 0, 0, 1.0};
  std::vector const spheres{sphere};

  // Origen muy cerca de la superficie
  render::vector const origin{1.0 - MIN_DISTANCE * 0.5, 0, 0};
  render::vector const direction{1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  // La intersección está demasiado cerca y debería ignorarse
  EXPECT_FALSE(ray.intersection);
}

TEST(SphereIntersect, NormalPointsOutward) {
  objects::sphere const sphere{0, 0, 0, 1.0};
  std::vector const spheres{sphere};

  render::vector const origin{2, 0, 0};
  render::vector const direction{-1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  // Normal geométrica apunta hacia +X (hacia el rayo)
  EXPECT_NEAR(ray.geometric_normal.x, 1.0, EPSILON);
  EXPECT_NEAR(ray.geometric_normal.y, 0.0, EPSILON);
  EXPECT_NEAR(ray.geometric_normal.z, 0.0, EPSILON);
}

TEST(SphereIntersect, NormalIsNormalized) {
  objects::sphere const sphere{5, 5, 5, 3.0};
  std::vector const spheres{sphere};

  render::vector const origin{0, 5, 5};
  render::vector const direction{1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);

  double const normal_magnitude = ray.geometric_normal.magnitude();
  EXPECT_NEAR(normal_magnitude, 1.0, EPSILON);
}

TEST(SphereIntersect, NormalAtDifferentPoints) {
  objects::sphere const sphere{0, 0, 0, 1.0};
  std::vector const spheres{sphere};

  // Test desde diferentes direcciones
  std::vector<std::pair<render::vector, render::vector>> const test_cases = {
    {{2, 0, 0}, {-1, 0, 0}}, // Desde +X
    {{0, 2, 0}, {0, -1, 0}}, // Desde +Y
    {{0, 0, 2}, {0, 0, -1}}, // Desde +Z
  };

  for (auto const & [origin, direction] : test_cases) {
    render::ray ray = create_test_ray(origin, direction);
    objects::sphere::sphere_intersect(spheres, ray, origin);

    EXPECT_TRUE(ray.intersection);
    EXPECT_NEAR(ray.geometric_normal.magnitude(), 1.0, EPSILON);
  }
}

TEST(SphereIntersect, ThreeSpheresSelectsClosest) {
  objects::sphere sphere1{0, 0, 30, 1.0};
  sphere1.material.type = "far";

  objects::sphere sphere2{0, 0, 20, 1.0};
  sphere2.material.type = "middle";

  objects::sphere sphere3{0, 0, 10, 1.0};
  sphere3.material.type = "near";

  std::vector<objects::sphere> const spheres{sphere1, sphere2, sphere3};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_EQ(ray.material.type, "near");
  EXPECT_NEAR(ray.distance, 9.0, EPSILON);
}

TEST(SphereIntersect, SpheresInDifferentDirections) {
  objects::sphere sphere1{5, 0, 0, 1.0};
  sphere1.material.type = "right";

  objects::sphere sphere2{0, 5, 0, 1.0};
  sphere2.material.type = "up";

  std::vector<objects::sphere> const spheres{sphere1, sphere2};

  // Rayo hacia la derecha
  render::vector const origin{0, 0, 0};
  render::vector const direction{1, 0, 0};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_EQ(ray.material.type, "right");
}

TEST(SphereIntersect, OverlappingSpheres) {
  // Dos esferas que se solapan
  objects::sphere sphere1{0, 0, 10, 2.0};
  sphere1.material.type = "first";

  objects::sphere sphere2{0, 0, 11, 2.0};
  sphere2.material.type = "second";

  std::vector<objects::sphere> const spheres{sphere1, sphere2};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  // Debe seleccionar la más cercana
  EXPECT_EQ(ray.material.type, "first");
  EXPECT_NEAR(ray.distance, 8.0, EPSILON);
}

TEST(SphereIntersect, NonNormalizedDirection) {
  objects::sphere sphere{0, 0, 10, 1.0};
  sphere.material.type = "test";
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 2};  // No normalizado

  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> bg{};
  render::ray ray(origin, direction, 0, bg);
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 4.5, EPSILON);
}

TEST(SphereIntersect, VeryLongDirection) {
  objects::sphere const sphere{0, 0, 100, 10.0};
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 100};  // Vector muy largo

  constexpr std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> bg{};
  render::ray ray(origin, direction, 0, bg);
  ray.distance     = render::DISTANCIA;
  ray.intersection = false;

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
}

TEST(SphereIntersect, TangentHit) {
  objects::sphere sphere{0, 0, 10, 1.0};
  sphere.material.type = "tangent_mat";
  std::vector const spheres{sphere};

  // Rayo tangente
  render::vector const origin{1, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 10.0, EPSILON);
  EXPECT_NEAR(std::abs(ray.geometric_normal.x), 1.0, EPSILON);
}

TEST(SphereIntersect, GrazingAngle) {
  objects::sphere const sphere{0, 0, 10, 1.0};
  std::vector const spheres{sphere};

  // Rayo casi tangente
  render::vector const origin{0.99, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
}

TEST(SphereIntersect, DiagonalRay) {
  objects::sphere const sphere{10, 10, 10, 2.0};
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{1, 1, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_GT(ray.distance, 0);
}

TEST(SphereConstructor, ValidSphere) {
  EXPECT_NO_THROW({ objects::sphere const sphere(1.0, 2.0, 3.0, 5.0); });
}

TEST(SphereConstructor, ZeroRadius) {
  EXPECT_THROW({ objects::sphere const sphere(0.0, 0.0, 0, 0.0); }, std::invalid_argument);
}

TEST(SphereConstructor, NegativeRadius) {
  EXPECT_THROW({ objects::sphere const sphere(1, 1, 1, -10.0); }, std::invalid_argument);
}

TEST(SphereConstructor, VerySmallRadius) {
  EXPECT_NO_THROW({ objects::sphere const sphere(0, 0, 0, 0.001); });
}

TEST(SphereConstructor, VeryLargeRadius) {
  EXPECT_NO_THROW({ objects::sphere const sphere(0, 0, 0, 1000.0); });
}

TEST(SphereMethod, GetRadius) {
  objects::sphere const sphere{10, 20, 30, 5.5};
  EXPECT_EQ(sphere.get_radius(), 5.5);
}

TEST(SphereMethod, GetRadiusAfterConstruction) {
  objects::sphere const sphere{0, 0, 0, 42.0};
  EXPECT_DOUBLE_EQ(sphere.get_radius(), 42.0);
}

TEST(SphereIntersect, VerySmallSphere) {
  objects::sphere const sphere{0, 0, 10, 1e-6};
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
}

TEST(SphereIntersect, VeryFarSphere) {
  objects::sphere const sphere{0, 0, 1e6, 1.0};
  std::vector const spheres{sphere};

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 1e6 - 1.0, 1.0);
}
