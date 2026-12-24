add_library(common STATIC
    "game/systems/movement_system.cpp"
    "net/gns.cpp"
    "net/packet_handler.cpp"
    "protocol/messages.cpp"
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
    ${PROJECT_SOURCE_DIR}
)
