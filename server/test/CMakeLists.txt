set(SOURCES
    "net/session.cpp"
)

add_executable(unit_snet ${SOURCES})

target_link_libraries(unit_snet PRIVATE
    project_options
    project_warnings
    gtest
    gtest_main
    server
)

gtest_discover_tests(unit_snet)
