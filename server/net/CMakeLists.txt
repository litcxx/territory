add_library(snet STATIC
    server.cpp
)

target_link_libraries(snet PRIVATE
    project_options
    project_warnings
    common
)

target_include_directories(snet PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

