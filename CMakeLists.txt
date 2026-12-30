cmake_minimum_required(VERSION 3.20)

project(Calculator LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_program(CLANG_FORMAT NAMES clang-format REQUIRED)
find_program(CLANG_TIDY NAMES clang-tidy REQUIRED)

message(STATUS "Clang-format: ${CLANG_FORMAT}")
message(STATUS "Clang-tidy: ${CLANG_TIDY}")

include(FetchContent)

set(MATH_REPOSITORY "https://github.com/badCodeNik/math-lib.git")
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/../math-library/.git")
    set(MATH_REPOSITORY "${CMAKE_CURRENT_SOURCE_DIR}/../math-library")
endif()

FetchContent_Declare(
        math
        GIT_REPOSITORY "${MATH_REPOSITORY}"
        GIT_TAG 086436ccf9caaf1248afa57c827698238d5a52dc
)

FetchContent_MakeAvailable(math)

add_executable(calculator
        src/main.cpp
        src/application.cpp
)

target_include_directories(calculator PRIVATE include)
target_link_libraries(calculator PRIVATE math_library)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_custom_target(format
        COMMAND ${CLANG_FORMAT} -i ${PROJECT_SOURCES}
        COMMENT "Formatting source files"
        VERBATIM
)

add_dependencies(calculator format)

set(CLANG_TIDY_COMMAND "${CLANG_TIDY}")

if(APPLE)
    execute_process(
            COMMAND xcrun --show-sdk-path
            OUTPUT_VARIABLE MACOS_SDK_PATH
            OUTPUT_STRIP_TRAILING_WHITESPACE
            COMMAND_ERROR_IS_FATAL ANY
    )

    list(APPEND CLANG_TIDY_COMMAND
            "--extra-arg=-isysroot"
            "--extra-arg=${MACOS_SDK_PATH}"
    )
endif()

set_target_properties(calculator PROPERTIES
        CXX_CLANG_TIDY "${CLANG_TIDY_COMMAND}"
)

install(TARGETS calculator
        RUNTIME DESTINATION bin
)
