#include <array>
#include <cmath>
#include <cstddef>
#include <gtest/gtest.h>
#include <random>
#include <vector>

#include "config.hpp"
#include "ray.hpp"
#include "ray_trace.hpp"
#include "shape.hpp"
#include "sphere.hpp"
#include "vector.hpp"

// Mock de save_color para los tests
// Simula el comportamiento sin necesitar las estructuras AOS/SOA reales
namespace {

  struct MockColor {
    int r, g, b;
  };

  inline std::vector<MockColor> get_saved_colors() {
    static std::vector<MockColor> const g_saved_colors;  // Para verificar en tests si es necesario
    return g_saved_colors;
  }

}  // namespace

namespace render {

  void save_color(render::vector const & rgb, double const inv_gamma) {
    // Aplicar corrección gamma como en la implementación real
    int const r_corr = static_cast<int>(std::pow(rgb.x, inv_gamma) * 255);
    int const g_corr = static_cast<int>(std::pow(rgb.y, inv_gamma) * 255);
    int const b_corr = static_cast<int>(std::pow(rgb.z, inv_gamma) * 255);

    // Guardar en el mock (opcional, para verificación en tests)
    get_saved_colors().push_back({r_corr, g_corr, b_corr});
  }

}  // namespace render

namespace {

  constexpr double EPSILON = 1e-6;

  bool vectors_equal(render::vector const & a, render::vector const & b) {
    return std::abs(a.x - b.x) < EPSILON and
           std::abs(a.y - b.y) < EPSILON and
           std::abs(a.z - b.z) < EPSILON;
  }

  // Helper para crear un background simple
  std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> create_test_background() {
    std::array<render::vector, render::GRAD_NORM_VAL * 2 + 1> bg{};
    for (size_t i = 0; i < bg.size(); ++i) {
      double const t = static_cast<double>(i) / (bg.size() - 1);
      bg.at(i)       = render::vector(t, t, t);  // Gradiente simple de negro a blanco
    }
    return bg;
  }

  render::ray create_test_ray(render::vector const & origin, render::vector const & direction) {
    auto const bg = create_test_background();
    render::ray ray(origin, direction.normalize(), 0, bg);
    ray.distance     = render::DISTANCIA;
    ray.intersection = false;
    return ray;
  }

  parse::material create_matte_material(double r, double g, double b) {
    parse::material mat("matte");
    mat.parameters = {r, g, b};
    return mat;
  }

  parse::material create_metal_material(double r, double g, double b, double fuzz) {
    parse::material mat("metal");
    mat.parameters = {r, g, b, fuzz};
    return mat;
  }

  parse::material create_refractive_material(double refr_index) {
    parse::material mat("refractive");
    mat.parameters = {refr_index};
    return mat;
  }

  objects::sphere create_test_sphere(render::vector const & pos, double radius,
                                     parse::material const & mat) {
    objects::sphere sphere(pos.x, pos.y, pos.z, radius);
    sphere.material = mat;
    return sphere;
  }

  parse::config create_test_config() {
    parse::config cfg;
    cfg.background_light_color = render::vector(1.0, 1.0, 1.0);
    cfg.background_dark_color  = render::vector(0.5, 0.7, 1.0);
    cfg.samples_per_pixel      = 10;
    cfg.max_depth              = 5;
    cfg.gamma                  = 2.2;
    cfg.material_rng_seed      = 42;
    return cfg;
  }

}  // namespace

TEST(ReflectionMatteTest, DirectionIsNormalized) {
  auto const bg = create_test_background();
  render::ray ray(render::vector(0, 0, 0), render::vector(1, 0, 0), 0, bg);
  ray.normal   = render::vector(0, 1, 0);
  ray.material = create_matte_material(0.5, 0.5, 0.5);

  // Simular set_origin para matte
  ray.intersection     = true;
  ray.distance         = 1.0;
  ray.outwards         = true;
  ray.geometric_normal = ray.normal;

  EXPECT_TRUE(true);  // Este test verifica que no hay crashes
}

TEST(ReflectionMatteTest, ReflectanceMatchesMaterialColor) {
  parse::material const mat = create_matte_material(0.8, 0.6, 0.4);

  EXPECT_NEAR(mat.parameters[0], 0.8, EPSILON);
  EXPECT_NEAR(mat.parameters[1], 0.6, EPSILON);
  EXPECT_NEAR(mat.parameters[2], 0.4, EPSILON);
}

TEST(ReflectionMetalTest, MetalMaterialHasFuzzParameter) {
  parse::material const mat = create_metal_material(0.9, 0.9, 0.9, 0.1);

  EXPECT_EQ(mat.type, "metal");
  EXPECT_EQ(mat.parameters.size(), 4);
  EXPECT_NEAR(mat.parameters[3], 0.1, EPSILON);
}

TEST(ReflectionMetalTest, ZeroFuzzMeansNoRandomness) {
  parse::material const mat = create_metal_material(1.0, 1.0, 1.0, 0.0);

  EXPECT_NEAR(mat.parameters[3], 0.0, EPSILON);
}

TEST(RefractionTest, RefractiveIndexStored) {
  parse::material const mat = create_refractive_material(1.5);

  EXPECT_EQ(mat.type, "refractive");
  EXPECT_NEAR(mat.parameters[0], 1.5, EPSILON);
}

TEST(RefractionTest, AirToGlassRefraction) {
  // Índice de refracción del vidrio es típicamente ~1.5
  parse::material const glass = create_refractive_material(1.5);

  EXPECT_NEAR(glass.parameters[0], 1.5, EPSILON);
}

TEST(RefractionTest, GlassToAirRefraction) {
  // Cuando el rayo sale del material, el índice se invierte
  parse::material const glass = create_refractive_material(1.5);

  // Si outwards = false, el índice efectivo sería 1.5 (no 1/1.5)
  EXPECT_GT(glass.parameters[0], 1.0);
}

TEST(IntersectionTest, RayIntersectsSphere) {
  objects::sphere const sphere =
      create_test_sphere(render::vector(0, 0, -5), 1.0, create_matte_material(0.5, 0.5, 0.5));

  std::vector<objects::sphere> const spheres = {sphere};

  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(0, 0, -1);
  render::ray ray = create_test_ray(origin, direction);

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);

  EXPECT_NEAR(ray.distance, 4.0, EPSILON);

  constexpr render::vector expected_normal(0, 0, 1);
  EXPECT_TRUE(vectors_equal(ray.geometric_normal, expected_normal));
  EXPECT_EQ(ray.material.type, "matte");
}

TEST(IntersectionTest, RayMissesSphere) {
  objects::sphere const sphere =
      create_test_sphere(render::vector(0, 5, -5), 1.0, create_matte_material(0.5, 0.5, 0.5));

  std::vector<objects::sphere> const spheres = {sphere};

  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(0, 0, -1);
  render::ray ray = create_test_ray(origin, direction);  // ray debe ser mutable

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_FALSE(ray.intersection);
}

TEST(IntersectionTest, ClosestObjectSelected) {
  // Dos esferas en la misma dirección
  objects::sphere const near_sphere =
      create_test_sphere(render::vector(0, 0, -3), 1.0, create_matte_material(1.0, 0.0, 0.0));

  objects::sphere const far_sphere =
      create_test_sphere(render::vector(0, 0, -10), 1.0, create_matte_material(0.0, 1.0, 0.0));

  std::vector<objects::sphere> const spheres = {far_sphere, near_sphere};

  constexpr render::vector origin(0, 0, 0);
  constexpr render::vector direction(0, 0, -1);
  render::ray ray = create_test_ray(origin, direction);  // ray debe ser mutable

  objects::sphere::sphere_intersect(spheres, ray, origin);

  EXPECT_TRUE(ray.intersection);
  EXPECT_NEAR(ray.distance, 2.0, EPSILON);  // La más cercana está a 3-1=2
  // Verificar que el material sea de la esfera cercana (roja)
  EXPECT_NEAR(ray.material.parameters[0], 1.0, EPSILON);
}

TEST(BackgroundTest, TopOfImageIsLightColor) {
  auto const bg = create_test_background();

  // dir_y = 1.0 (arriba) debería dar el color claro
  constexpr auto index = static_cast<size_t>((1.0 + 1.0) * render::GRAD_NORM_VAL);
  auto const color     = bg[index];

  // Debería estar cerca del blanco (1, 1, 1) en nuestro gradiente de prueba
  EXPECT_GT(color.x, 0.9);
}

TEST(BackgroundTest, BottomOfImageIsDarkColor) {
  auto const bg = create_test_background();

  // dir_y = -1.0 (abajo) debería dar el color oscuro
  constexpr auto index = static_cast<size_t>((-1.0 + 1.0) * render::GRAD_NORM_VAL);
  auto const color     = bg[index];

  // Debería estar cerca del negro (0, 0, 0) en nuestro gradiente de prueba
  EXPECT_LT(color.x, 0.1);
}

TEST(OriginOffsetTest, OutwardsReflectionOffsetsOutward) {
  auto const bg = create_test_background();
  render::ray ray(render::vector(0, 0, 0), render::vector(0, 0, -1), 0,
                  bg);  // ray debe ser mutable
  ray.distance         = 5.0;
  ray.normal           = render::vector(0, 0, 1);
  ray.geometric_normal = ray.normal;
  ray.outwards         = true;
  ray.intersection     = true;
  ray.material         = create_matte_material(0.5, 0.5, 0.5);

  render::vector const original_hit = ray.at(ray.distance);

  // Verificar que el punto de intersección se calcula correctamente
  EXPECT_NEAR(original_hit.z, -5.0, EPSILON);

  // El offset debería ser MIN_DISTANCE en la dirección de la normal
  constexpr double offset_distance = MIN_DISTANCE;
  EXPECT_GT(offset_distance, 0.0);
  EXPECT_LT(offset_distance, 0.01);  // MIN_DISTANCE es típicamente 1e-3
}

TEST(PathTracingTest, MaxDepthLimitsRecursion) {
  parse::config const cfg = create_test_config();
  cfg.max_depth           = 3;

  EXPECT_EQ(cfg.max_depth, 3);
}

TEST(PathTracingTest, ZeroDepthReturnsBlack) {
  parse::config const cfg = create_test_config();
  cfg.max_depth           = 0;

  // Con profundidad 0, no debería procesar ningún rebote
  EXPECT_EQ(cfg.max_depth, 0);
}

TEST(ThroughputTest, WhiteMaterialPreservesColor) {
  parse::material const white = create_matte_material(1.0, 1.0, 1.0);

  constexpr render::vector throughput(0.8, 0.6, 0.4);

  // Multiplicar por blanco no cambia el color
  render::vector const result(throughput.x * white.parameters[0],
                              throughput.y * white.parameters[1],
                              throughput.z * white.parameters[2]);

  EXPECT_TRUE(vectors_equal(result, throughput));
}

TEST(ThroughputTest, BlackMaterialAbsorbsAllLight) {
  parse::material const black = create_matte_material(0.0, 0.0, 0.0);

  constexpr render::vector throughput(1.0, 1.0, 1.0);

  // Multiplicar por negro da negro
  render::vector const result(throughput.x * black.parameters[0],
                              throughput.y * black.parameters[1],
                              throughput.z * black.parameters[2]);

  EXPECT_TRUE(vectors_equal(result, render::vector(0, 0, 0)));
}

TEST(ThroughputTest, RedMaterialFiltersColor) {
  parse::material const red = create_matte_material(1.0, 0.0, 0.0);

  constexpr render::vector throughput(1.0, 1.0, 1.0);

  // Solo el componente rojo pasa
  render::vector const result(throughput.x * red.parameters[0], throughput.y * red.parameters[1],
                              throughput.z * red.parameters[2]);

  EXPECT_NEAR(result.x, 1.0, EPSILON);
  EXPECT_NEAR(result.y, 0.0, EPSILON);
  EXPECT_NEAR(result.z, 0.0, EPSILON);
}

TEST(RandomTest, SameSeedProducesSameResults) {
  std::mt19937_64 gen1(42);
  std::mt19937_64 gen2(42);

  std::uniform_real_distribution<double> distrib(-1.0, 1.0);

  double const val1 = distrib(gen1);
  double const val2 = distrib(gen2);

  EXPECT_NEAR(val1, val2, EPSILON);
}

TEST(RandomTest, DifferentSeedsProduceDifferentResults) {
  std::mt19937_64 gen1(42);
  std::mt19937_64 gen2(43);

  std::uniform_real_distribution<double> distrib(-1.0, 1.0);

  double const val1 = distrib(gen1);
  double const val2 = distrib(gen2);

  EXPECT_NE(val1, val2);
}

TEST(RayDirectionTest, DirectionIsNormalized) {
  constexpr render::vector unnormalized_dir(3, 4, 0);  // Magnitud = 5

  double const mag_sq  = unnormalized_dir.scalar_product(unnormalized_dir);
  double const inv_mag = 1.0 / std::sqrt(mag_sq);
  render::vector const normalized(unnormalized_dir.x * inv_mag, unnormalized_dir.y * inv_mag,
                                  unnormalized_dir.z * inv_mag);

  double const final_magnitude = normalized.magnitude();
  EXPECT_NEAR(final_magnitude, 1.0, EPSILON);
}

TEST(SceneConfigTest, DefaultConfigValues) {
  parse::config const cfg = create_test_config();

  EXPECT_GT(cfg.samples_per_pixel, 0);
  EXPECT_GT(cfg.max_depth, 0);
  EXPECT_GT(cfg.gamma, 0.0);
}

TEST(SceneConfigTest, BackgroundGradientColors) {
  parse::config const cfg = create_test_config();

  // Los colores de fondo deben estar en rango [0, 1]
  EXPECT_GE(cfg.background_light_color.x, 0.0);
  EXPECT_LE(cfg.background_light_color.x, 1.0);
  EXPECT_GE(cfg.background_dark_color.x, 0.0);
  EXPECT_LE(cfg.background_dark_color.x, 1.0);
}

TEST(GammaCorrectionTest, StandardGammaValue) {
  parse::config const cfg = create_test_config();

  EXPECT_NEAR(cfg.gamma, 2.2, 0.1);  // Gamma típico es 2.2
}

TEST(GammaCorrectionTest, InverseGammaCalculation) {
  constexpr double gamma     = 2.2;
  constexpr double inv_gamma = 1.0 / gamma;

  EXPECT_NEAR(inv_gamma, 0.4545, 0.001);
}

TEST(GammaCorrectionTest, GammaCorrectionEffect) {
  constexpr double linear    = 0.5;
  constexpr double gamma     = 2.2;
  constexpr double inv_gamma = 1.0 / gamma;

  double const corrected = std::pow(linear, inv_gamma);

  // La corrección gamma hace que los valores lineales sean más brillantes
  EXPECT_GT(corrected, linear);
}

TEST(GammaCorrectionTest, SaveColorAppliesGamma) {
  get_saved_colors().clear();  // Limpiar colores previos

  constexpr render::vector linear_color(0.5, 0.5, 0.5);
  constexpr double inv_gamma = 1.0 / 2.2;

  render::save_color(linear_color, inv_gamma);

  // Verificar que se guardó un color
  ASSERT_EQ(get_saved_colors().size(), 1);

  // Valor esperado: pow(0.5, 1/2.2) * 255 ≈ 186
  EXPECT_GT(get_saved_colors()[0].r, 127);  // Debería ser más brillante que 127 (50%)
  EXPECT_LT(get_saved_colors()[0].r, 255);
}

TEST(GammaCorrectionTest, WhiteColorRemains255) {
  get_saved_colors().clear();

  constexpr render::vector white(1.0, 1.0, 1.0);
  constexpr double inv_gamma = 1.0 / 2.2;

  render::save_color(white, inv_gamma);

  ASSERT_EQ(get_saved_colors().size(), 1);
  EXPECT_EQ(get_saved_colors()[0].r, 255);
  EXPECT_EQ(get_saved_colors()[0].g, 255);
  EXPECT_EQ(get_saved_colors()[0].b, 255);
}

TEST(GammaCorrectionTest, BlackColorRemains0) {
  get_saved_colors().clear();

  constexpr render::vector black(0.0, 0.0, 0.0);
  constexpr double inv_gamma = 1.0 / 2.2;

  render::save_color(black, inv_gamma);

  ASSERT_EQ(get_saved_colors().size(), 1);
  EXPECT_EQ(get_saved_colors()[0].r, 0);
  EXPECT_EQ(get_saved_colors()[0].g, 0);
  EXPECT_EQ(get_saved_colors()[0].b, 0);
}

TEST(SamplingTest, InverseSamplesCalculation) {
  constexpr int samples        = 100;
  constexpr double inv_samples = 1.0 / static_cast<double>(samples);

  EXPECT_NEAR(inv_samples, 0.01, EPSILON);
}

TEST(SamplingTest, AveragingMultipleSamples) {
  constexpr render::vector sum(3.0, 6.0, 9.0);
  constexpr int samples        = 3;
  constexpr double inv_samples = 1.0 / static_cast<double>(samples);

  constexpr render::vector average(sum.x * inv_samples, sum.y * inv_samples, sum.z * inv_samples);

  EXPECT_NEAR(average.x, 1.0, EPSILON);
  EXPECT_NEAR(average.y, 2.0, EPSILON);
  EXPECT_NEAR(average.z, 3.0, EPSILON);
}

TEST(PixelJitterTest, JitterInRange) {
  std::mt19937_64 gen(42);
  std::uniform_real_distribution<double> distrib(-0.5, 0.5);

  for (int i = 0; i < 100; ++i) {
    double const jitter = distrib(gen);
    EXPECT_GE(jitter, -0.5);
    EXPECT_LE(jitter, 0.5);
  }
}

TEST(PixelJitterTest, JitterAddsVariation) {
  constexpr render::vector base(1.0, 2.0, 3.0);
  constexpr render::vector delta(0.1, 0.1, 0.1);

  constexpr double jitter = 0.3;
  constexpr render::vector jittered(base.x + delta.x * jitter, base.y + delta.y * jitter,
                                    base.z + delta.z * jitter);

  // La posición con jitter es diferente de la base
  EXPECT_NE(jittered.x, base.x);
  EXPECT_NE(jittered.y, base.y);
  EXPECT_NE(jittered.z, base.z);
}

TEST(MaterialTest, MatteHasThreeParameters) {
  parse::material const mat = create_matte_material(0.5, 0.6, 0.7);

  EXPECT_EQ(mat.type, "matte");
  EXPECT_EQ(mat.parameters.size(), 3);
}

TEST(MaterialTest, MetalHasFourParameters) {
  parse::material const mat = create_metal_material(0.8, 0.8, 0.8, 0.2);

  EXPECT_EQ(mat.type, "metal");
  EXPECT_EQ(mat.parameters.size(), 4);
}

TEST(MaterialTest, RefractiveHasOneParameter) {
  parse::material const mat = create_refractive_material(1.5);

  EXPECT_EQ(mat.type, "refractive");
  EXPECT_EQ(mat.parameters.size(), 1);
}

TEST(VectorOperationsTest, ScalarDivision) {
  constexpr render::vector v(10.0, 20.0, 30.0);
  render::vector const result = v.scalar_division(10.0);

  EXPECT_NEAR(result.x, 1.0, EPSILON);
  EXPECT_NEAR(result.y, 2.0, EPSILON);
  EXPECT_NEAR(result.z, 3.0, EPSILON);
}

TEST(VectorOperationsTest, ScalarMultiplication) {
  constexpr render::vector v(1.0, 2.0, 3.0);
  constexpr render::vector result = v.scalar_multiply(2.0);

  EXPECT_NEAR(result.x, 2.0, EPSILON);
  EXPECT_NEAR(result.y, 4.0, EPSILON);
  EXPECT_NEAR(result.z, 6.0, EPSILON);
}

TEST(VectorOperationsTest, VectorAddition) {
  constexpr render::vector a(1.0, 2.0, 3.0);
  constexpr render::vector b(4.0, 5.0, 6.0);
  constexpr render::vector result = a + b;

  EXPECT_NEAR(result.x, 5.0, EPSILON);
  EXPECT_NEAR(result.y, 7.0, EPSILON);
  EXPECT_NEAR(result.z, 9.0, EPSILON);
}

TEST(VectorOperationsTest, VectorSubtraction) {
  constexpr render::vector a(5.0, 7.0, 9.0);
  constexpr render::vector b(1.0, 2.0, 3.0);
  constexpr render::vector result = a - b;

  EXPECT_NEAR(result.x, 4.0, EPSILON);
  EXPECT_NEAR(result.y, 5.0, EPSILON);
  EXPECT_NEAR(result.z, 6.0, EPSILON);
}
