#include <gtest/gtest.h>
#include <numbers>

#include "pov.hpp"
#include "config.hpp"


TEST(PovTest, DefaultConfigInitialization) {
  constexpr parse::config cfg;
  const render::pov pov_obj(cfg);

  // Verificar que se inicializaron los valores básicos
  EXPECT_TRUE(pov_obj.posicion == cfg.camera_position);
  EXPECT_TRUE(pov_obj.destino == cfg.camera_target);
  EXPECT_TRUE(pov_obj.norte == cfg.camera_north);
}

TEST(PovTest, ImageSizeCalculation) {
  parse::config cfg;
  cfg.image_width = 1920;
  cfg.aspect_width = 16;
  cfg.aspect_length = 9;

  const render::pov pov_obj(cfg);

  EXPECT_EQ(pov_obj.tamanio_imagen[0], 1920);
  EXPECT_EQ(pov_obj.tamanio_imagen[1], 1080);
}

TEST(PovTest, ImageSizeCustomRatio) {
  parse::config cfg;
  cfg.image_width = 800;
  cfg.aspect_width = 4;
  cfg.aspect_length = 3;

  const render::pov pov_obj(cfg);

  EXPECT_EQ(pov_obj.tamanio_imagen[0], 800);
  EXPECT_EQ(pov_obj.tamanio_imagen[1], 600);
}

TEST(PovTest, FocalVectorCalculation) {
  parse::config cfg;
  cfg.camera_position = render::vector(0.0, 0.0, -10.0);
  cfg.camera_target = render::vector(0.0, 0.0, 0.0);

  const render::pov pov_obj(cfg);

  constexpr render::vector expected(0.0, 0.0, -10.0);
  EXPECT_TRUE(pov_obj.vector_focal == expected);
}

TEST(PovTest, FocalDistanceCalculation) {
  parse::config cfg;
  cfg.camera_position = render::vector(0.0, 0.0, -10.0);
  cfg.camera_target = render::vector(0.0, 0.0, 0.0);

  const render::pov pov_obj(cfg);

  EXPECT_TRUE(pov_obj.distancia_focal == 10.0);
}

TEST(PovTest, FieldOfViewConversion) {
  parse::config cfg;
  cfg.field_of_view = 90.0;
  cfg.camera_position = render::vector(0.0, 0.0, -10.0);

  const render::pov pov_obj(cfg);

  // El ángulo debe estar en radianes
  EXPECT_TRUE(pov_obj.angulo == std::numbers::pi / 2.0);
}

TEST(PovTest, DirectorVectorsOrthogonal) {
  constexpr parse::config cfg;
  const render::pov pov_obj(cfg);

  // Los vectores directores deben ser ortogonales entre sí
  const double dot_u_v = pov_obj.director_u.scalar_product(pov_obj.director_v);
  const double dot_u_vf = pov_obj.director_u.scalar_product(pov_obj.director_vf);
  const double dot_v_vf = pov_obj.director_v.scalar_product(pov_obj.director_vf);

  EXPECT_TRUE(dot_u_v == 0.0);
  EXPECT_TRUE(dot_u_vf == 0.0);
  EXPECT_TRUE(dot_v_vf == 0.0);
}

TEST(PovTest, DirectorVectorsNormalized) {
  constexpr parse::config cfg;
  const render::pov pov_obj(cfg);

  // Los vectores directores deben ser unitarios
  EXPECT_TRUE(pov_obj.director_u.magnitude() == 1.0);
  EXPECT_TRUE(pov_obj.director_v.magnitude() == 1.0);
  EXPECT_TRUE(pov_obj.director_vf.magnitude() == 1.0);
}

TEST(PovTest, WindowSizePositive) {
  constexpr parse::config cfg;
  const render::pov pov_obj(cfg);

  // El tamaño de la ventana debe ser positivo
  EXPECT_GT(pov_obj.tamanio_ventana[0], 0.0);
  EXPECT_GT(pov_obj.tamanio_ventana[1], 0.0);
}

TEST(PovTest, VectorPvNegativeDirection) {
  constexpr parse::config cfg;
  const render::pov pov_obj(cfg);

  // vector_pv debe tener sentido opuesto a director_v
  // porque las coordenadas Y crecen hacia abajo en la imagen
  const render::vector normalized_pv = pov_obj.vector_pv.normalize();
  const render::vector neg_v = pov_obj.director_v.invert();

  EXPECT_TRUE(normalized_pv == neg_v);
}