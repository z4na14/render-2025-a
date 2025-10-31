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

TEST(SphereTest, GetRadius) {
  objects::sphere const sphere{10, 20, 30, 5.5};
  EXPECT_EQ(sphere.get_radius(), 5.5);
}

TEST(SphereTest, InvalidRadius) {
  EXPECT_THROW({ objects::sphere const s(0, 0, 0, 0.0); }, std::invalid_argument);
  EXPECT_THROW({ objects::sphere const s(1, 1, 1, -10); }, std::invalid_argument);
}
