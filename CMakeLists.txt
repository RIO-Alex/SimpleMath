cmake_minimum_required(VERSION 3.22)

project(SimpleMath LANGUAGES CXX)

add_library(SimpleMath INTERFACE)

target_include_directories(SimpleMath INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)