add_library(game STATIC
    systems/movement_system.cpp
)

target_link_libraries(game PRIVATE
    project_options
    project_warnings
)

target_include_directories(game PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
