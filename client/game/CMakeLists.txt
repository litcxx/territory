add_library(cgame STATIC
    "world/world.cpp"
)

target_link_libraries(cgame PRIVATE
    project_options
    project_warnings
    common
)

target_link_directories(cgame PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)
