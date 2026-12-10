add_library(sgame STATIC
    world/world.cpp
)

target_link_libraries(sgame PRIVATE
    project_options
    project_warnings
    common
)

target_include_directories(sgame PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

