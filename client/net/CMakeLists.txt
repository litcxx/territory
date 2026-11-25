add_library(cnet STATIC
    session.cpp
)

target_link_libraries(cnet PRIVATE
    project_options
    project_warnings
    GameNetworkingSockets::GameNetworkingSockets
)

target_include_directories(cnet PUBLIC
    ${CMAKE_SOURCE_DIR}/common
)
