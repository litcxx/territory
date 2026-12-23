cmake_minimum_required(VERSION 4.4)

project(territory)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(BUILD_SERVER "Build dedicated server" ON)
option(BUILD_CLIENT "Build game client" ON)
option(BUILD_TESTS  "Build tests" ON)

add_subdirectory(compile_flags)
add_subdirectory(clang_format_tidy)
add_subdirectory(third_party)
add_subdirectory(common)
add_subdirectory(proto)

if (BUILD_SERVER)
    add_subdirectory(server)
endif()

if (BUILD_CLIENT)
    add_subdirectory(client)
endif()

if (BUILD_TESTS)
    enable_testing()
    include(GoogleTest)
    add_subdirectory(test)
    add_subdirectory(server/test)
    # add_subdirectory(client/test)
    add_subdirectory(common/test)
endif()
