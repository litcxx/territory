add_library(cnet STATIC
    client.cpp
)

target_link_libraries(cnet PRIVATE
    project_options
    project_warnings
    common
)

target_include_directories(cnet PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}"
)
