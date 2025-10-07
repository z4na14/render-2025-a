add_library(common STATIC
        include/log.hpp)

target_sources(common 
    PRIVATE 
        src/vector.cpp
        src/log.cpp
)

target_compile_definitions(common
    PUBLIC
        # Si estamos en modo debug, pasarle la definicion al compilador
        $<$<CONFIG:Debug>:DEBUG>
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL)
