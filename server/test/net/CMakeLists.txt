add_executable(unit_snet session.cpp)

target_link_libraries(unit_snet PRIVATE
    project_options
    project_warnings
    GameNetworkingSockets::GameNetworkingSockets
    proto
    gtest
    gtest_main
    snet
)

target_include_directories(unit_snet PRIVATE
    ${CMAKE_SOURCE_DIR}/common
)

add_test(
    NAME unit_snet
    COMMAND unit_snet
)
