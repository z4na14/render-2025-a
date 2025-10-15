add_executable(render-aos)
target_sources(render-aos 
    PRIVATE
        src/main.cpp
)
target_include_directories(render-aos PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(render-aos PRIVATE Microsoft.GSL::GSL common)

# PUBLIC INCLUDES

target_sources (render-aos
    PUBLIC
        src/color.cpp
        src/output.cpp
)

target_include_directories (render-aos
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)