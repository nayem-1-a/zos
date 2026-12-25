
cmake_minimum_required(VERSION 3.16)

project(ZOS
    VERSION 0.1.0
    DESCRIPTION "Universal Operating System"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(zos-core
    src/core/main.cpp
)

target_compile_features(zos-core PRIVATE cxx_std_17)

if(MSVC)
    target_compile_options(zos-core PRIVATE /W4)
else()
    target_compile_options(zos-core PRIVATE -Wall -Wextra)
endif()
