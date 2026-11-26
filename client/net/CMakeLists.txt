find_package(SDL3 CONFIG REQUIRED)
find_package(SDL3_image CONFIG REQUIRED)

add_library(cnet STATIC
    session.cpp
)

target_link_libraries(cnet PRIVATE
    project_options
    project_warnings
    GameNetworkingSockets::GameNetworkingSockets
    SDL3::SDL3
    PUBLIC
    proto
)

target_include_directories(cnet PUBLIC
    ${CMAKE_SOURCE_DIR}/common
)
