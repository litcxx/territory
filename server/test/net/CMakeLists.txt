add_executable(unit_snet session.cpp)

target_link_libraries(unit_snet PRIVATE
    project_options
    project_warnings
    gtest
    gtest_main
)

gtest_discover_tests(unit_snet)
