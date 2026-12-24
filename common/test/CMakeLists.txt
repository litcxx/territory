set(SOURCES
    "game/systems/movement_system.cpp"
    "net/packet_handler.cpp"
)

add_executable(unit_common ${SOURCES})

target_link_libraries(unit_common PRIVATE
    project_options
    project_warnings
    gtest
    gtest_main
    common
)

gtest_discover_tests(unit_common)
