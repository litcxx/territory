add_executable(smoke_net net.cpp)

target_link_libraries(smoke_net PRIVATE
    project_options
    project_warnings
    GameNetworkingSockets::GameNetworkingSockets
    proto
    gtest
    gtest_main
    snet
    sgame
    cnet
)

target_include_directories(smoke_net PRIVATE
    ${CMAKE_SOURCE_DIR}/common
)

gtest_discover_tests(smoke_net)
