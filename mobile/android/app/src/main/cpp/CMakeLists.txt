cmake_minimum_required(VERSION 3.22.1)
project(zos_mobile LANGUAGES CXX)

add_library(zos_mobile SHARED native-lib.cpp)
target_compile_features(zos_mobile PRIVATE cxx_std_17)
target_compile_options(zos_mobile PRIVATE -Wall -Wextra -Wpedantic)
