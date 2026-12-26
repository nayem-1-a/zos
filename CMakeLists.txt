
cmake_minimum_required(VERSION 3.16)

project(ZOS VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(zos-core
    src/core/main.cpp
    src/hal/hardware.cpp
)

target_include_directories(zos-core PRIVATE
    src/core
    src/hal
)

if(MSVC)
    target_compile_options(zos-core PRIVATE /W4)
else()
    target_compile_options(zos-core PRIVATE
        -Wall
        -Wextra
    )
endif()
