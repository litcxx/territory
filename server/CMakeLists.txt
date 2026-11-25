add_executable(server main.cpp)

target_link_libraries(server PRIVATE
    project_options
    project_warnings
    snet
    GameNetworkingSockets::GameNetworkingSockets
)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/net)
