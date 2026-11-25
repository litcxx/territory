add_executable(client main.cpp)

target_link_libraries(client PRIVATE
    project_options
    project_warnings
    cnet
    GameNetworkingSockets::GameNetworkingSockets
)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/net)
