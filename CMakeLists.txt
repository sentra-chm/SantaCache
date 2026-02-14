cmake_minimum_required(VERSION 3.12)
project(SantaCache)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(pybind11 REQUIRED)

pybind11_add_module(santacache
    binding.cpp
    temp_cache.h
    temp_cache.cpp
)

target_compile_definitions(santacache PRIVATE VERSION_INFO=${EXAMPLE_VERSION_INFO})
