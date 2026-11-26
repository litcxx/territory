find_package(Protobuf CONFIG REQUIRED)

add_library(proto STATIC game.proto)

target_link_libraries(proto PUBLIC protobuf::libprotobuf)
target_include_directories(proto PUBLIC ${CMAKE_CURRENT_BINARY_DIR})

message(${CMAKE_CURRENT_BINARY_DIR})

protobuf_generate(
    TARGET proto
    LANGIAGE cpp
)
