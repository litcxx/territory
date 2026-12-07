add_executable(server main.cpp)

target_link_libraries(server PRIVATE
    project_options
    project_warnings
    snet
    sgame
    common
)

add_subdirectory(net)
add_subdirectory(game)
