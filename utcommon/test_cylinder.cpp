#include <array>
#include <cmath>
#include <gtest/gtest.h>
#include <stdexcept>
#include <vector>

#include "cylinder.hpp"
#include "ray.hpp"
#include "shape.hpp"
#include "vector.hpp"

namespace {

  constexpr double EPSILON = 1e-6;

  bool vectors_equal(render::vector const & a, render::vector const & b) {
    return std::abs(a.x - b.x) < EPSILON and
           std::abs(a.y - b.y) < EPSILON and
           std::abs(a.z - b.z) < EPSILON;
  }

  // Crea un background por defecto para el rayo
  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> create_default_background() {
    std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> bg{};
    for (auto & v : bg) {
      v = render::vector({0, 0, 0});
    }
    return bg;
  }

  render::ray create_default_ray(render::vector const & origin, render::vector const & direction) {
    auto const bg = create_default_background();
    render::ray ray(origin, direction.normalize(), 0, bg);
    ray.distance     = render::DISTANCIA;
    ray.intersection = false;
    return ray;
  }

  objects::cylinder create_test_cylinder(render::vector const & pos, double const radius,
                                         render::vector const & dir) {
    objects::cylinder cyl(pos.x, pos.y, pos.z, radius);
    cyl.direction = dir;
    cyl.material  = parse::material("matte");
    return cyl;
  }

}  // namespace

TEST(CylinderConstructorTest, ValidCylinder) {
  EXPECT_NO_THROW({ objects::cylinder const cyl(1, 2, 3, 1.5); });
}

TEST(CylinderConstructorTest, NegativeRadiusThrows) {
  EXPECT_THROW({ objects::cylinder const cyl(0, 0, 0, -1.0); }, std::invalid_argument);
}

TEST(CylinderConstructorTest, ZeroRadiusValid) {
  EXPECT_NO_THROW({ objects::cylinder const cyl(0, 0, 0, 0.0); });
}

TEST(CylinderConstructorTest, DefaultDirection) {
  objects::cylinder const cyl(0, 0, 0, 1.0);
  EXPECT_TRUE(vectors_equal(cyl.direction, render::vector(1, 0, 0)));
}

TEST(CylinderPerpendicularTest, BasicPerpendicular) {
  constexpr render::vector a(1, 1, 0);
  constexpr render::vector b(0, 1, 0);
  render::vector const result = objects::cylinder::perpendicular(a, b);

  // El resultado debería ser perpendicular a b
  EXPECT_NEAR(result.scalar_product(b), 0.0, EPSILON);
}

TEST(CylinderPerpendicularTest, AlreadyPerpendicular) {
  constexpr render::vector a(1, 0, 0);
  constexpr render::vector b(0, 1, 0);
  render::vector const result = objects::cylinder::perpendicular(a, b);

  EXPECT_TRUE(vectors_equal(result, a));
}

TEST(CylinderPerpendicularTest, ParallelVectors) {
  constexpr render::vector a(2, 0, 0);
  constexpr render::vector b(1, 0, 0);
  render::vector const result = objects::cylinder::perpendicular(a, b);

  // El componente perpendicular debería ser cero
  EXPECT_NEAR(result.magnitude(), 0.0, EPSILON);
}

TEST(CylinderPerpendicularTest, NullVectorB) {
  constexpr render::vector a(1, 2, 3);
  constexpr render::vector b({0, 0, 0});
  render::vector const result = objects::cylinder::perpendicular(a, b);

  // Debería devolver 'a' sin modificar
  EXPECT_TRUE(vectors_equal(result, a));
}

TEST(CylinderIntersectionTest, RayIntersectsCylinderCurvedSurface) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo desde afuera hacia el cilindro vertical
  constexpr render::vector origin(-3, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 2.0, EPSILON);  // Distancia hasta x = -1
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, render::vector(-1, 0, 0)));
}

TEST(CylinderIntersectionTest, RayTangentToCylinder) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo tangente al cilindro (debería intersectar justo en el borde)
  constexpr render::vector origin(-3, 1, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  // Tangente: discriminante ≈ 0, debería detectar intersección
  EXPECT_TRUE(ray.intersection);
}

TEST(CylinderIntersectionTest, RayMissesCylinder) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo que pasa por encima del cilindro
  constexpr render::vector origin(-3, 0, 2);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(CylinderIntersectionTest, RayIntersectsCylinderFromInside) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo desde dentro del cilindro hacia afuera
  constexpr render::vector origin({0, 0, 0});
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 1.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, render::vector(1, 0, 0)));
}

TEST(CylinderIntersectionTest, RayParallelToAxis) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo paralelo al eje del cilindro, pero desplazado
  constexpr render::vector origin(0.5, -3, 0);
  constexpr render::vector direction(0, 1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  // Debería intersectar la base inferior
  EXPECT_NEAR(ray.distance, 1.0, EPSILON);
}

TEST(CylinderBaseTest, RayIntersectsUpperBase) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo desde arriba hacia la base superior
  constexpr render::vector origin(0, 3, 0);
  constexpr render::vector direction(0, -1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 1.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, render::vector(0, 1, 0)));
}

TEST(CylinderBaseTest, RayIntersectsLowerBase) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo desde abajo hacia la base inferior
  constexpr render::vector origin(0, -3, 0);
  constexpr render::vector direction(0, 1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 1.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, render::vector(0, -1, 0)));
}

TEST(CylinderBaseTest, RayMissesBaseOutsideRadius) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo hacia la base pero fuera del radio
  constexpr render::vector origin(2, 3, 0);
  constexpr render::vector direction(0, -1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(CylinderBaseTest, RayIntersectsBaseAtEdge) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo hacia el borde de la base
  constexpr render::vector origin(1, 3, 0);
  constexpr render::vector direction(0, -1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 1.0, EPSILON);
}

TEST(CylinderHeightTest, RayIntersectsCylinderButAboveHeight) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo que intersectaría la superficie curva pero está fuera de la altura
  constexpr render::vector origin(-3, 3, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(CylinderHeightTest, RayIntersectsCylinderAtExactHeight) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo que intersecta justo en el límite de altura
  constexpr render::vector origin(-3, 2, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
}

TEST(CylinderOrientationTest, HorizontalCylinderIntersection) {
  objects::cylinder const horizontal_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(4, 0, 0));

  // Rayo hacia cilindro horizontal
  constexpr render::vector origin(0, -3, 0);
  constexpr render::vector direction(0, 1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(horizontal_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 2.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, render::vector(0, -1, 0)));
}

TEST(CylinderMinDistanceTest, IntersectionTooClose) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Intersección muy cercana al origen (debería ignorarse)
  constexpr render::vector origin(-1.0001, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  // La primera intersección está muy cerca, debería tomar la segunda
  EXPECT_TRUE(ray.intersection);
  EXPECT_GT(ray.distance, MIN_DISTANCE);
}

TEST(CylinderMultipleTest, MultipleCylindersClosestIntersection) {
  objects::cylinder const near_cyl = create_test_cylinder({2, 0, 0}, 1.0, render::vector(0, 4, 0));
  objects::cylinder const far_cyl  = create_test_cylinder({6, 0, 0}, 1.0, render::vector(0, 4, 0));

  constexpr render::vector origin(-3, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(far_cyl);
  cylinders.push_back(near_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 4.0, EPSILON);  // Cilindro más cercano en x=1
}

TEST(CylinderNormalTest, NormalIsNormalized) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  constexpr render::vector origin(-3, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  double const normal_magnitude = ray.geometric_normal.magnitude();
  EXPECT_NEAR(normal_magnitude, 1.0, EPSILON);
}

TEST(CylinderNormalTest, OutwardsFlagSetCorrectly) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo desde afuera
  constexpr render::vector origin(-3, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_TRUE(ray.outwards);
}

TEST(CylinderAngledTest, DiagonalRayIntersection) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo diagonal que intersecta el cilindro
  constexpr render::vector origin(-3, -1, 0);
  constexpr render::vector direction(1, 1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_GT(ray.distance, 0);
}

TEST(CylinderAngledTest, CylinderAtAngle) {
  // Cilindro con eje diagonal
  objects::cylinder const angled_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(2, 2, 0));

  constexpr render::vector origin(0, -3, 0);
  constexpr render::vector direction(0, 1, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(angled_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  // Debería haber alguna intersección
  EXPECT_TRUE(ray.intersection);
}

TEST(CylinderNoIntersectionTest, EmptyCylinderList) {
  constexpr render::vector origin({0, 0, 0});
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  constexpr std::vector<objects::cylinder> cylinders;
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(CylinderNoIntersectionTest, RayPointingAway) {
  objects::cylinder const vertical_cyl =
      create_test_cylinder({0, 0, 0}, 1.0, render::vector(0, 4, 0));

  // Rayo apuntando en dirección opuesta al cilindro
  constexpr render::vector origin(-3, 0, 0);
  constexpr render::vector direction(-1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(vertical_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(CylinderSizeTest, SmallRadiusCylinder) {
  objects::cylinder const small_cyl = create_test_cylinder({0, 0, 0}, 0.1, render::vector(0, 2, 0));

  constexpr render::vector origin(-1, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(small_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 0.9, EPSILON);
}

TEST(CylinderSizeTest, LargeRadiusCylinder) {
  objects::cylinder const large_cyl = create_test_cylinder({0, 0, 0}, 5.0, render::vector(0, 2, 0));

  constexpr render::vector origin(-10, 0, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(large_cyl);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 5.0, EPSILON);
}

TEST(CylinderPositionTest, RayIntersectsCylinderAtNonZeroY) {
  objects::cylinder const cyl_at_y = create_test_cylinder({0, 5, 0}, 1.0, render::vector(0, 4, 0));

  constexpr render::vector origin(-3, 5, 0);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(cyl_at_y);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 2.0, EPSILON);
}

TEST(CylinderPositionTest, RayIntersectsCylinderAtNonZeroZ) {
  // Este test usa un valor Z distinto de cero.
  // Cilindro vertical (eje Y) centrado en (0, 0, 5)
  objects::cylinder const cyl_at_z = create_test_cylinder({0, 0, 5}, 1.0, render::vector(0, 4, 0));

  // Rayo desde afuera hacia el cilindro (que está en z=5)
  constexpr render::vector origin(-3, 0, 5);
  constexpr render::vector direction(1, 0, 0);
  render::ray ray = create_default_ray(origin, direction);

  std::vector<objects::cylinder> cylinders;
  cylinders.push_back(cyl_at_z);
  objects::cylinder::cylinder_intersections(cylinders, ray, origin);

  // Debería intersectar en x=-1 (en el sistema de coordenadas del cilindro)
  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 2.0, EPSILON);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, render::vector(-1, 0, 0)));
}
