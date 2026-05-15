cmake_minimum_required(VERSION 3.16)
project(warbird LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# DLL 目标
add_library(warbird SHARED
    src/warbird.cpp
    src/log.cpp
    src/obfuscator.cpp
    src/dump.cpp
)

target_include_directories(warbird PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# 定义导出宏
target_compile_definitions(warbird PRIVATE WARBIRD_BUILD_DLL)

set_target_properties(warbird PROPERTIES
    OUTPUT_NAME warbird
    PREFIX ""                 # 去掉 MinGW 默认的 lib 前缀
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
    LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
    ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib
)
