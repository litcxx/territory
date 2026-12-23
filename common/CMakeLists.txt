add_library(common STATIC
    "net/gns.cpp"
    "protocol/messages.cpp"
    "net/packet_handler.cpp"
)

target_link_libraries(common
    PRIVATE
    project_options
    project_warnings
    PUBLIC
    GameNetworkingSockets::GameNetworkingSockets
    proto
)

target_include_directories(common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

add_subdirectory(game)
