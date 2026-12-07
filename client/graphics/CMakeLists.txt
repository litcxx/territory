find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_library(cgraphics STATIC
    app.cpp
)

target_link_libraries(cgraphics PRIVATE
    project_options
    project_warnings
    SDL3::SDL3
    common
)

target_include_directories(cgraphics PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
