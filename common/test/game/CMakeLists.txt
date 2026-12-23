add_executable(unit_game
    systems/movement_system.cpp
)

target_link_libraries(unit_game PRIVATE
    project_options
    project_warnings
    gtest
    gtest_main
    game
)

gtest_discover_tests(unit_game)
