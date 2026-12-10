add_executable(client main.cpp)

target_link_libraries(client PRIVATE
    project_options
    project_warnings
    cnet
    cgraphics
    common
)

add_subdirectory(net)
add_subdirectory(graphics)
add_subdirectory(game)
