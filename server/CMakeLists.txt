add_library(server STATIC
    "game/world/world.cpp"
    "net/server.cpp"
    "net/session.cpp"
)

target_include_directories(server PUBLIC
    ${PROJECT_SOURCE_DIR}
)

target_link_libraries(server PRIVATE
    project_options
    project_warnings
    common
)

add_executable(srv main.cpp)

target_link_libraries(srv PRIVATE
    project_options
    project_warnings
    common
    server
)
