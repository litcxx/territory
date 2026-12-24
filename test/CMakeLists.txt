set(SOURCES
    "smoke_net/net.cpp"
)

add_executable(smoke ${SOURCES})

target_link_libraries(smoke PRIVATE
    project_options
    project_warnings
    common
    client
    server
    gtest
    gtest_main
)

gtest_discover_tests(smoke)
