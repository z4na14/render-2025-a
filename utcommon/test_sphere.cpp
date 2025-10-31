#include <array>
#include <gtest/gtest.h>
#include <limits>

#include "ray.hpp"
#include "shape.hpp"
#include "sphere.hpp"
#include "vector.hpp"
#include <stdexcept>
#include <vector>

// Tests para las intersecciones de las esferas
TEST(SphereIntersect, NormalHit) {
  // Primer test: Una intersección simple en la esfera
  objects::sphere sphere1{0, 0, 10, 1.0};
  sphere1.material.type = "matte";

  std::vector<objects::sphere> const spheres{sphere1};
  render::vector const ray_origin{0, 0, 0};
  render::vector const direction{0, 0, 1};

  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const background_color;

  render::ray ray{ray_origin, direction,       false, std::numeric_limits<double>::infinity(),
                  0,          background_color};

  objects::sphere::sphere_intersect(spheres, ray, ray_origin);

  EXPECT_NEAR(ray.distance, 9.0, 1e-6);
  EXPECT_NEAR(ray.normal.z, -1.0, 1e-6);
  EXPECT_EQ(ray.material.type, "matte");
}

TEST(SphereIntersectTest, NonNormalizedDirection) {
  objects::sphere s(0, 0, 10, 1.0);
  s.material.type                            = "non_norm_mat";
  std::vector<objects::sphere> const spheres = {s};

  render::vector const origin(0, 0, 0);

  // Uso de un vector no normalizado
  render::vector const direction(0, 0, 2);

  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const background_array;
  render::ray ray(origin, direction, false, std::numeric_limits<double>::infinity(), 0,
                  background_array);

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

  render::vector const origin{0, 0, 0};
  render::vector const direction{0, 0, 1};
  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const background;

  render::ray ray{origin, direction, false, std::numeric_limits<double>::infinity(), 0, background};

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_DOUBLE_EQ(ray.distance, 9.0);
  EXPECT_EQ(ray.material.type, "metal");
}

TEST(SphereIntersectTest, TangentHit) {
  // Test de rayo tangente con la esfera
  // Esfera en (0, 0, 10) con radio 1.0
  objects::sphere s(0, 0, 10, 1.0);
  s.material.type                            = "tangent_mat";
  std::vector<objects::sphere> const spheres = {s};

  // Rayo desde (1, 0, 0) apuntando hacia (0, 0, 1)
  // Este rayo pasa justo por el "ecuador" X de la esfera.
  render::vector const origin(1, 0, 0);
  render::vector const direction(0, 0, 1);
  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const background_array;

  render::ray ray(origin, direction, false, std::numeric_limits<double>::infinity(), 0,
                  background_array);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_NEAR(ray.distance, 10.0, 1e-6);

  EXPECT_NEAR(ray.normal.x, 1.0, 1e-6);
  EXPECT_NEAR(ray.normal.y, 0.0, 1e-6);
  EXPECT_NEAR(ray.normal.z, 0.0, 1e-6);
  EXPECT_EQ(ray.material.type, "tangent_mat");
}

TEST(SphereIntersectTest, ShadowAcneAvoidance) {
  // Esfera en (0, 0, 0) con radio 1.0
  objects::sphere const s(0, 0, 0, 1.0);
  std::vector<objects::sphere> const spheres = {s};

  // Simulamos un rayo que acaba de chocar en la superficie de la esfera.
  // El origen del nuevo rayo está en (0, 1, 0), justo en la superficie.
  render::vector const origin(0, 1.0, 0);

  // La dirección del nuevo rayo es la normal (apuntando hacia afuera)
  render::vector const direction = origin.normalize();  // (0, 1, 0)
  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> const background_array;

  render::ray ray(origin, direction, false, std::numeric_limits<double>::infinity(), 0,
                  background_array);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_NEAR(ray.distance, 2.0, 1e-6);
}

TEST(SphereTest, GetRadius) {
  objects::sphere const sphere{10, 20, 30, 5.5};
  EXPECT_EQ(sphere.get_radius(), 5.5);
}

TEST(SphereTest, InvalidRadius) {
  EXPECT_THROW({ objects::sphere const s(0, 0, 0, 0.0); }, std::invalid_argument);
  EXPECT_THROW({ objects::sphere const s(1, 1, 1, -10); }, std::invalid_argument);
}
