add_library(common STATIC)

target_sources(common
    PRIVATE 
        src/vector.cpp
        src/log_handler.cpp
        src/parse_input.cpp
        src/shapes/cylinder.cpp
        src/shapes/sphere.cpp
        src/shapes/shape.cpp
)

target_compile_definitions(common
    PUBLIC
        # Si estamos en modo debug, pasarle la definicion al compilador
        $<$<CONFIG:Debug>:DEBUG>
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL)
