add_library(common STATIC)

target_sources(common
    PRIVATE 
        src/vector.cpp
        src/sphere.cpp
        src/cylinder.cpp
        src/time_handler.cpp
        src/scene_parser.cpp
        src/config_parser.cpp
        src/shape.cpp
        src/pov.cpp
        src/ray_trace.cpp
)

target_compile_definitions(common
    PUBLIC
        # Si estamos en modo debug, pasarle la definicion al compilador
        $<$<CONFIG:Debug>:DEBUG>
)

target_include_directories(common PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include

        # Usar header diferente dependiendo del perfil de CMake
        $<IF:$<CONFIG:Debug>,
            ${CMAKE_CURRENT_SOURCE_DIR}/include/debug,
            ${CMAKE_CURRENT_SOURCE_DIR}/include/release
        >)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL)
