cmake_minimum_required(VERSION 4.4)

project(territory)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

add_library(project_options INTERFACE)
target_compile_features(project_options INTERFACE cxx_std_23)

if(SANITIZER STREQUAL "address")
    set(san_flags -fsanitize=address,undefined -fno-sanitize=vptr)
elseif(SANITIZER STREQUAL "thread")
    set(san_flags -fsanitize=thread)
elseif(SANITIZER STREQUAL "none")
    set(san_flags "")
else()
    message(FATAL_ERROR "Unknown SANITIZER (none|address|thread)")
endif()

set(debug_flags -g -fno-omit-frame-pointer ${san_flags})

target_compile_options(project_options INTERFACE
    "$<$<CONFIG:Debug>:${debug_flags}>"
    "$<$<CONFIG:Release>:-O3;-g;-fno-omit-frame-pointer>"
)
target_link_options(project_options INTERFACE "$<$<CONFIG:Debug>:${san_flags}>")

add_library(project_warnings INTERFACE)
target_compile_options(project_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Werror
    -Wconversion -Wsign-conversion
    -Wold-style-cast
)

add_subdirectory(server)
add_subdirectory(client)
add_subdirectory(third_party)
add_subdirectory(common)
add_subdirectory(proto)

option(TEST "Build tests" ON)
if (TEST)
    enable_testing()
    add_subdirectory(test)
endif()
