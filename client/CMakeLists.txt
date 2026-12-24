find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_library(client STATIC
    "game/world/world.cpp"
    "graphics/app.cpp"
    "net/client.cpp"
)

target_link_libraries(client PRIVATE
    project_options
    project_warnings
    common
    SDL3::SDL3
)

target_include_directories(client PUBLIC
    ${PROJECT_SOURCE_DIR}
)

add_executable(cli main.cpp)

target_link_libraries(cli PRIVATE
    project_options
    project_warnings
    common
    client
    SDL3::SDL3
)

