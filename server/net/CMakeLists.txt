add_library(snet STATIC
    server.cpp
)

target_link_libraries(snet PRIVATE
    project_options
    project_warnings
    GameNetworkingSockets::GameNetworkingSockets
    PUBLIC
    proto
)

target_include_directories(snet PUBLIC
    ${CMAKE_SOURCE_DIR}/common
)

