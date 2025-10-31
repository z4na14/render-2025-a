set(COMMON_SRC_FILES 
  "${CMAKE_SOURCE_DIR}/common/src/scene_parser.cpp"
  "${CMAKE_SOURCE_DIR}/common/src/config_parser.cpp"
  "${CMAKE_SOURCE_DIR}/common/src/pov.cpp"
  "${CMAKE_SOURCE_DIR}/common/src/sphere.cpp"
  "${CMAKE_SOURCE_DIR}/common/src/ray.cpp"
)

set(CURRENT_DIR_SRC_FILES 
  "${CMAKE_CURRENT_SOURCE_DIR}/test_config_parser.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/test_scene_parser.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/test_pov.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/test_sphere.cpp"
  "${CMAKE_CURRENT_SOURCE_DIR}/test_vector.cpp"
)

add_unit_test_target(
  TARGET_NAME utcommon
  SOURCE_FILES ${COMMON_SRC_FILES} ${CURRENT_DIR_SRC_FILES}
  LIBRARY_FILTER common
  COVERAGE_DIR coverage-common
  LIBRARY_TO_LINK common
)