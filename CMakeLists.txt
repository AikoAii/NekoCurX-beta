cmake_minimum_required(VERSION 3.20)
project(NekoCurX VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable testing
include(CTest)

# Strict warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(
        -Wall -Wextra -Wpedantic
        -Wcast-align -Wconversion -Wsign-conversion
        -Wdouble-promotion
        -Wformat=2 -Wimplicit-fallthrough
        -Wnon-virtual-dtor -Wold-style-cast
        -Woverloaded-virtual -Wshadow
        -Wunused
    )
endif()

# Directories for include
set(INCLUDE_DIRS
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Core Library
add_library(nekocurx_core
    src/core/image.cpp
    src/core/cursor.cpp
)
target_include_directories(nekocurx_core PUBLIC ${INCLUDE_DIRS})

# IO Library
add_library(nekocurx_io
    src/io/file.cpp
)
target_include_directories(nekocurx_io PUBLIC ${INCLUDE_DIRS})

# Parser Library
add_library(nekocurx_parser
    src/parser/xcursor.cpp
    src/parser/cur.cpp
    src/parser/ani.cpp
)
target_include_directories(nekocurx_parser PUBLIC ${INCLUDE_DIRS})
target_link_libraries(nekocurx_parser PRIVATE nekocurx_core nekocurx_io)

# Theme Library
add_library(nekocurx_theme STATIC 
    src/theme/inf_parser.cpp
    src/theme/mapper.cpp
    src/theme/builder.cpp
    src/theme/installer.cpp
    src/theme/validator.cpp
)
target_include_directories(nekocurx_theme PUBLIC ${INCLUDE_DIRS})
target_link_libraries(nekocurx_theme PRIVATE nekocurx_core nekocurx_io nekocurx_parser nekocurx_writer)

# Writer Library
add_library(nekocurx_writer
    src/writer/xcursor.cpp
)
target_include_directories(nekocurx_writer PUBLIC ${INCLUDE_DIRS})
target_link_libraries(nekocurx_writer PRIVATE nekocurx_core nekocurx_io)

# Converter Library
add_library(nekocurx_converter
    src/converter/converter.cpp
)
target_include_directories(nekocurx_converter PUBLIC ${INCLUDE_DIRS})
target_link_libraries(nekocurx_converter PRIVATE nekocurx_core nekocurx_io nekocurx_parser nekocurx_writer)

# CLI Executable
add_executable(nkx
    src/cli/main.cpp
)
target_include_directories(nkx PRIVATE ${INCLUDE_DIRS})
    target_link_libraries(nkx PRIVATE nekocurx_core nekocurx_io nekocurx_parser nekocurx_writer nekocurx_converter nekocurx_theme)

# Tests
if(BUILD_TESTING)
    # Core Tests
    add_executable(test_core_image tests/test_core_image.cpp)
    target_link_libraries(test_core_image PRIVATE nekocurx_core)
    add_test(NAME test_core_image COMMAND test_core_image)

    # IO Tests
    add_executable(test_io tests/test_io.cpp)
    target_link_libraries(test_io PRIVATE nekocurx_io)
    add_test(NAME test_io COMMAND test_io)

    # Parser Tests
    add_executable(test_parser_xcursor tests/test_parser_xcursor.cpp)
    target_link_libraries(test_parser_xcursor PRIVATE nekocurx_parser)
    add_test(NAME test_parser_xcursor COMMAND test_parser_xcursor)

    add_executable(test_parser_cur tests/test_parser_cur.cpp)
    target_link_libraries(test_parser_cur PRIVATE nekocurx_parser)
    add_test(NAME test_parser_cur COMMAND test_parser_cur)

    add_executable(test_parser_ani tests/test_parser_ani.cpp)
    target_link_libraries(test_parser_ani PRIVATE nekocurx_parser)
    add_test(NAME test_parser_ani COMMAND test_parser_ani)

    # Writer Tests
    add_executable(test_writer_xcursor tests/test_writer_xcursor.cpp)
    target_link_libraries(test_writer_xcursor PRIVATE nekocurx_writer nekocurx_parser)
    add_test(NAME test_writer_xcursor COMMAND test_writer_xcursor)

    # Theme Tests
    add_executable(test_theme_inf tests/test_theme_inf.cpp)
    target_link_libraries(test_theme_inf PRIVATE nekocurx_theme)
    add_test(NAME test_theme_inf COMMAND test_theme_inf)

    add_executable(test_theme_mapper tests/test_theme_mapper.cpp)
    target_link_libraries(test_theme_mapper PRIVATE nekocurx_theme nekocurx_core)
    add_test(NAME test_theme_mapper COMMAND test_theme_mapper)
    add_executable(test_theme_builder tests/test_theme_builder.cpp)
    target_link_libraries(test_theme_builder PRIVATE nekocurx_theme nekocurx_core nekocurx_io)
    add_test(NAME test_theme_builder COMMAND test_theme_builder)

    add_executable(test_theme_installer tests/test_theme_installer.cpp)
    target_link_libraries(test_theme_installer PRIVATE nekocurx_theme nekocurx_core nekocurx_io)
    add_test(NAME test_theme_installer COMMAND test_theme_installer)

    add_executable(test_theme_validator tests/test_theme_validator.cpp)
    target_link_libraries(test_theme_validator PRIVATE nekocurx_theme nekocurx_core nekocurx_io)
    add_test(NAME test_theme_validator COMMAND test_theme_validator)
endif()
