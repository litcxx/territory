set(FORMAT_PATTERNS
    "${CMAKE_SOURCE_DIR}/server/*.cpp"
    "${CMAKE_SOURCE_DIR}/server/*.hpp"
    "${CMAKE_SOURCE_DIR}/client/*.cpp"
    "${CMAKE_SOURCE_DIR}/client/*.hpp"
    "${CMAKE_SOURCE_DIR}/common/*.cpp"
    "${CMAKE_SOURCE_DIR}/common/*.hpp"
    "${CMAKE_SOURCE_DIR}/test/*.cpp"
    "${CMAKE_SOURCE_DIR}/test/*.hpp"
)

set(TIDY_PATTERNS
    "${CMAKE_SOURCE_DIR}/server/*.cpp"
    "${CMAKE_SOURCE_DIR}/client/*.cpp"
    "${CMAKE_SOURCE_DIR}/common/*.cpp"
    "${CMAKE_SOURCE_DIR}/test/*.cpp"
)

option(USE_CLANG_FORMAT "Enable clang-format targets" ON)
if(USE_CLANG_FORMAT)
    find_program(CLANG_FORMAT NAMES clang-format-23 clang-format)

    if(CLANG_FORMAT)
        file(GLOB_RECURSE CLANG_FORMAT_SRC CONFIGURE_DEPENDS ${FORMAT_PATTERNS})

        add_custom_target(clang-format-fix
            COMMAND ${CLANG_FORMAT} --style=file -i ${CLANG_FORMAT_SRC}
            WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
            COMMENT "Formatting ${PROJECT_NAME} with ${CLANG_FORMAT}..."
            COMMAND_EXPAND_LISTS
            VERBATIM
        )

        add_custom_target(clang-format-check
            COMMAND ${CLANG_FORMAT} --style=file --dry-run --Werror ${CLANG_FORMAT_SRC}
            WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
            COMMENT "Checking format ${PROJECT_NAME} with ${CLANG_FORMAT}..."
            COMMAND_EXPAND_LISTS
            VERBATIM
        )
    else()
        message(WARNING "clang-format is not found")
    endif()
endif()

option(USE_CLANG_TIDY "Enable clang-tidy target" ON)
if(USE_CLANG_TIDY)
    find_program(CLANG_TIDY NAMES clang-tidy-23 clang-tidy)

    if(CLANG_TIDY)
        file(GLOB_RECURSE CLANG_TIDY_SRC CONFIGURE_DEPENDS ${TIDY_PATTERNS})

        add_custom_target(clang-tidy-check
            COMMAND ${CLANG_TIDY}
                    -p "${CMAKE_BINARY_DIR}"
                    --config-file=${CMAKE_SOURCE_DIR}/.clang-tidy
                    ${CLANG_TIDY_SRC}
            WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
            COMMENT "Running clang-tidy ..."
            COMMAND_EXPAND_LISTS
            VERBATIM
        )
    else()
        message(WARNING "clang-tidy is not found")
    endif()
endif()
